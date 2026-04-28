#include "../inc/Server.hpp"
#include "../inc/Client.hpp"
#include "../inc/Channel.hpp"
#include "../inc/Colors.hpp"
#include "../inc/IrcMessageBuilder.hpp"

void Server::handleNewConnection()
{
	int fdNewClient = accept(_listenSocket, NULL, NULL);
	if (fdNewClient == -1)
	{
		perror("accept");
		return;
	}

	if (fcntl(fdNewClient, F_SETFL, O_NONBLOCK) == -1)
	{
		perror("fcntl");
		close(fdNewClient);
		return;
	}

	struct sockaddr_storage addr;
	socklen_t addr_len = sizeof(addr);

	if (getpeername(fdNewClient, (struct sockaddr*)&addr, &addr_len) == -1)
	{
		perror("getpeername");
		close(fdNewClient);
		return;
	}

	char host[NI_MAXHOST];

	if (getnameinfo((struct sockaddr*)&addr, addr_len, host, sizeof(host), NULL, 0, NI_NUMERICHOST) != 0)
	{
		std::cerr << "Erreur lors de la récupération du nom d'hôte." << std::endl;
		close(fdNewClient);
		return;
	}

    Client *newClient = new (std::nothrow) Client(fdNewClient);
    if (newClient == NULL)
    {
        std::cerr << "Échec de l'allocation mémoire pour le nouvel objet Client." << std::endl;
        close(fdNewClient);
        return;
    }

	std::string defaultHost = "unknown";

	_serverIp = host;
	if (host[0] != '\0')
		newClient->setHostname(host);
	else
		newClient->setHostname(LOCALHOST);

	_clients.push_back(newClient);

	FD_SET(fdNewClient, &_masterSet);
	if (fdNewClient > _fdMax)
		_fdMax = fdNewClient;

	printClientInfo(fdNewClient, host);
}

void Server::handleClientMessage(Client *client)
{
    if (client->getSocket() < 0)
    {
        std::cout << "Tentative de lecture sur un socket fermé, client ignoré." << std::endl;
        return;
    }

	char buffer[IRC_BUFFER_SIZE];
	int bytesRead = recv(client->getSocket(), buffer, sizeof(buffer) - 1, 0);
	if (bytesRead <= 0)
	{
		if (bytesRead == 0)
			std::cout << "Le client " << client->getSocket() << " (" << client->getNickname() << ") a fermé la connexion." << NC << std::endl;
		else
		{
			std::cerr << "Erreur lors de la réception des données du client " << client->getSocket()
					  << " (" << client->getNickname() << "): " << strerror(errno) << std::endl;
		}
		removeClient(client);
	}
	else
	{
		buffer[bytesRead] = '\0';
		std::string& messageBuffer = client->getMessageBuffer();

		if (messageBuffer.size() + strlen(buffer) > MAX_MESSAGE_BUFFER_SIZE)
		{
			std::cout << "Buffer overflow attempt from client " << client->getSocket()
					  << " (" << client->getNickname() << "), disconnecting." << std::endl;
			removeClient(client);
			return;
		}

		messageBuffer.append(buffer);

		std::string::size_type pos;
		while ((pos = messageBuffer.find('\n')) != std::string::npos)
		{
			std::string message = messageBuffer.substr(0, pos);
			messageBuffer.erase(0, pos + 1);
			if (!message.empty() && message[message.size() - 1] == '\r')
				message.erase(message.size() - 1);
			processCommand(client, message);
		}
	}
}

void Server::removeClient(Client *client)
{
    std::set<Channel*> clientChannels = client->getChannels();
    for (std::set<Channel*>::const_iterator it = clientChannels.begin(); it != clientChannels.end(); ++it)
    {
        Channel* channel = *it;
        std::string hostname = client->getHostname();
        if (hostname.empty())
            hostname = LOCALHOST;

        std::string quitMsg = IrcMessageBuilder::buildQuitMessage(
            client->getNickname(),
            client->getUsername(),
            hostname,
            "Connection lost"
        );

        const std::vector<Client*>& channelClients = channel->getClients();
        for (std::vector<Client*>::const_iterator clientIt = channelClients.begin();
             clientIt != channelClients.end(); ++clientIt)
        {
            if (*clientIt != client && (*clientIt)->getSocket() >= 0)
            {
                send((*clientIt)->getSocket(), quitMsg.c_str(), quitMsg.length(), 0);
            }
        }

        bool wasOperator = channel->isOperator(client);
        channel->removeClient(client);

        if (!channel->getClients().empty() && wasOperator)
        {
            const std::vector<Client*> &remainingClients = channel->getClients();
            bool hasOperator = false;
            for (size_t i = 0; i < remainingClients.size(); ++i)
            {
                if (channel->isOperator(remainingClients[i]))
                {
                    hasOperator = true;
                    break;
                }
            }

            if (!hasOperator && !remainingClients.empty())
            {
                Client* newOp = remainingClients[0];
                channel->addOperator(newOp);

                std::cout << "NEW OPERATOR (QUIT): " << newOp->getNickname()
                          << " promoted to operator in " << channel->getName() << std::endl;

                std::string modeMsg = IrcMessageBuilder::buildModeChangeMessage(
                    _serverName, "server", getServerIp(), channel->getName(), "+o " + newOp->getNickname()
                );
                modeMsg += "\r\n";
                for (size_t i = 0; i < remainingClients.size(); ++i)
                {
                    if (remainingClients[i]->getSocket() >= 0)
                    {
                        send(remainingClients[i]->getSocket(), modeMsg.c_str(), modeMsg.length(), 0);
                    }
                }
            }
        }

        if (channel->getClients().empty())
        {
            _channels.erase(channel->getName());
            delete channel;
        }
    }
    client->clearChannels();

    int clientSocket = client->getSocket();
    if (clientSocket >= 0)
    {
        close(clientSocket);
        FD_CLR(clientSocket, &_masterSet);
    }
    client->setSocket(-1);
	_clients.erase(std::remove(_clients.begin(), _clients.end(), client), _clients.end());
	_clientsToRemove.push_back(client);
}

void Server::registerClient(Client *client)
{
	if (!client->isRegistered() && client->hasSentPass() && client->hasSentNick() && client->hasSentUser())
	{
		client->setRegistered(true);
		sendMotd(client);
	}
}