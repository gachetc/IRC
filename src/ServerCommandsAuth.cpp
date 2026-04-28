#include "../inc/Server.hpp"
#include "../inc/Client.hpp"
#include "../inc/Channel.hpp"
#include "../inc/Colors.hpp"

void Server::handleCapCommand(Client *client, const std::vector<std::string> &params)
{
	if (params.size() < 2)
	{
		std::string nick = client->isRegistered() ? client->getNickname() : "*";
		std::string error = IrcMessageBuilder::buildNeedMoreParamsError(_serverName, "CAP");
		send(client->getSocket(), error.c_str(), error.length(), 0);
		return;
	}

	std::string subCommand = params[1];

	if (subCommand == "LS")
	{
		std::string capabilities = "";
		std::string nick = client->isRegistered() ? client->getNickname() : "*";
		std::string response = IrcMessageBuilder::buildCapabilityListMessage(_serverName, nick, capabilities);
		send(client->getSocket(), response.c_str(), response.length(), 0);
	}
	else if (subCommand == "END")
	{
		// CAP END : Confirme la fin de négociation des capacités
		// Le client peut maintenant procéder à l'authentification normale (PASS/NICK/USER)

		// std::cout << "Client " << client->getSocket() << " a terminé la négociation CAP" << std::endl;
	}
	else
	{
		std::string nick = client->isRegistered() ? client->getNickname() : "*";
		std::string error = IrcMessageBuilder::buildInvalidCapSubcommandError(_serverName, nick, subCommand);
		send(client->getSocket(), error.c_str(), error.length(), 0);
	}
}

void Server::handlePassCommand(Client *client, const std::vector<std::string> &params)
{
	if (client->hasSentPass())
	{
		std::string error = IrcMessageBuilder::buildAlreadyRegisteredError(_serverName);
		send(client->getSocket(), error.c_str(), error.length(), 0);
		return;
	}

	if (params.size() < 2)
	{
		std::string error = IrcMessageBuilder::buildNeedMoreParamsError(_serverName, "PASS");
		send(client->getSocket(), error.c_str(), error.length(), 0);
		return;
	}

	std::string password = params[1];
	if (password != _password)
	{
		std::string error = IrcMessageBuilder::buildPasswordMismatchError(_serverName);
		send(client->getSocket(), error.c_str(), error.length(), 0);
		std::string disconnectMsg = IrcMessageBuilder::buildDisconnectMessage(
			"Closing connection due to incorrect password. Please close your client and reconnect with the correct password."
		);
		send(client->getSocket(), disconnectMsg.c_str(), disconnectMsg.length(), 0);
		removeClient(client);
		return;
	}
	client->setSentPass(true);
}

bool Server::isValidNickname(const std::string &nickname)
{
	if (nickname.empty() || nickname.length() > 9)
		return false;

	std::string specialChars = "-[]\\`^{}|";

	char firstChar = nickname[0];
	if (!std::isalpha(static_cast<unsigned char>(firstChar)) && specialChars.find(firstChar) == std::string::npos)
		return false;

	for (size_t i = 1; i < nickname.length(); ++i)
	{
		char c = nickname[i];
		if (!std::isalnum(static_cast<unsigned char>(c)) && specialChars.find(c) == std::string::npos)
			return false;
	}

	return true;
}

void Server::handleNickCommand(Client *client, const std::vector<std::string> &params)
{
	if (params.size() < 2)
	{
		std::string error = IrcMessageBuilder::buildNoNicknameGivenError(_serverName);
		send(client->getSocket(), error.c_str(), error.length(), 0);
		return;
	}

	std::string newNickname = params[1];
	if (!isValidNickname(newNickname))
	{
		std::string error = IrcMessageBuilder::buildErroneousNicknameError(_serverName, newNickname);
		send(client->getSocket(), error.c_str(), error.length(), 0);
		return;
	}

    std::vector<Client*> ghostClients;
    for (std::vector<Client*>::iterator it = _clients.begin(); it != _clients.end(); ++it)
    {
        if ((*it)->getSocket() < 0)
        {
            ghostClients.push_back(*it);
        }
    }

    for (std::vector<Client*>::iterator ghost = ghostClients.begin(); ghost != ghostClients.end(); ++ghost)
    {
        std::cout << "GHOST CLIENT REMOVED: Client with socket " << (*ghost)->getSocket()
                  << " and nickname '" << (*ghost)->getNickname() << "'" << std::endl;
        _clients.erase(std::remove(_clients.begin(), _clients.end(), *ghost), _clients.end());
    }

	for (std::vector<Client*>::iterator it = _clients.begin(); it != _clients.end(); ++it)
	{
		if ((*it)->getNickname() == newNickname && *it != client && (*it)->getSocket() >= 0)
		{
			std::cout << "NICKNAME CONFLICT: Client " << client->getSocket()
					  << " tried to use nickname '" << newNickname
					  << "' but it's already used by Client " << (*it)->getSocket() << std::endl;
			std::string error = IrcMessageBuilder::buildNicknameInUseError(_serverName, newNickname);
			send(client->getSocket(), error.c_str(), error.length(), 0);
			return;
		}
	}

	if (client->isRegistered())
	{
		std::string hostname = client->getHostname();

		if (hostname.empty())
			hostname = LOCALHOST;

		std::string nickChangeMsg = IrcMessageBuilder::buildNickChangeMessage(client->getNickname(), client->getUsername(), hostname, newNickname);

		std::set<Client*> clientsToNotify;

		clientsToNotify.insert(client);

		const std::set<Channel*>& channels = client->getChannels();
		
		for (std::set<Channel*>::const_iterator chanIt = channels.begin(); chanIt != channels.end(); ++chanIt)
		{
			const std::vector<Client*>& channelClients = (*chanIt)->getClients();
			for (std::vector<Client*>::const_iterator clientIt = channelClients.begin(); clientIt != channelClients.end(); ++clientIt)
			{
				if ((*clientIt)->isRegistered() && (*clientIt)->getSocket() >= 0)
					clientsToNotify.insert(*clientIt);
			}
		}

		for (std::set<Client*>::iterator it = clientsToNotify.begin(); it != clientsToNotify.end(); ++it)
		{
			send((*it)->getSocket(), nickChangeMsg.c_str(), nickChangeMsg.length(), 0);
		}
	}

	client->setNickname(newNickname);
	std::cout << getBackgroundColorCode(client->getSocket())
			<< "\nClient " << client->getSocket()
			<< " changed nickname to " << newNickname
			<< NC << CLEAR_LINE << std::endl;

	if (!client->isRegistered())
		client->setSentNick(true);
}

bool Server::isValidUsername(const std::string &username)
{
	if (username.empty() || username.length() > 10)
		return false;

	for (size_t i = 0; i < username.length(); ++i)
	{
		char c = username[i];
		if (!std::isalnum(static_cast<unsigned char>(c)) && c != '_' && c != '-')
			return false;
	}

	return true;
}

void Server::handleUserCommand(Client *client, const std::vector<std::string> &params)
{
	if (client->hasSentUser())
	{
		std::string error = IrcMessageBuilder::buildAlreadyRegisteredError(_serverName);
		send(client->getSocket(), error.c_str(), error.length(), 0);
		return;
	}

	if (params.size() < 5)
	{
		std::string error = IrcMessageBuilder::buildNeedMoreParamsError(_serverName, "USER");
		send(client->getSocket(), error.c_str(), error.length(), 0);
		return;
	}

	std::string username = params[1];
	std::string hostname = params[2];
	std::string servername = params[3];
	std::string realname = params[4];

	if (realname[0] == ':')
	{
		realname = realname.substr(1);
		for (size_t i = 5; i < params.size(); ++i)
		{
			realname += " " + params[i];
		}
	}

	if (!isValidUsername(username))
	{
		std::string error = IrcMessageBuilder::buildErroneousUsernameError(_serverName, username);
		send(client->getSocket(), error.c_str(), error.length(), 0);
		return;
	}

	if (hostname.empty())
	{
		hostname = "unknown";
	}

	client->setUsername(username);
	client->setHostname(hostname);
	client->setServername(servername);
	client->setRealname(realname);

	client->setSentUser(true);
}

void Server::sendMotd(Client *client)
{
	std::string nick = client->getNickname();
	std::string username = client->getUsername();
	std::string welcome = IrcMessageBuilder::buildWelcomeMessage(_serverName, nick, client->getRealname(), getServerIp());
	send(client->getSocket(), welcome.c_str(), welcome.length(), 0);

	std::string yourHost = IrcMessageBuilder::buildYourHostMessage(_serverName, nick, "1.0");
	send(client->getSocket(), yourHost.c_str(), yourHost.length(), 0);

	std::string created = IrcMessageBuilder::buildServerCreatedMessage(_serverName, nick, "at some point in the past");
	send(client->getSocket(), created.c_str(), created.length(), 0);

	std::string myInfo = IrcMessageBuilder::buildMyInfoMessage(_serverName, nick, "1.0", "", "itkol");
	send(client->getSocket(), myInfo.c_str(), myInfo.length(), 0);

	std::string motdStart = IrcMessageBuilder::buildMotdStartMessage(_serverName, nick);
	send(client->getSocket(), motdStart.c_str(), motdStart.length(), 0);

	std::string motd = IrcMessageBuilder::buildMotdMessage(_serverName, nick, "Welcome to our IRC server!");
	send(client->getSocket(), motd.c_str(), motd.length(), 0);

	std::string motdEnd = IrcMessageBuilder::buildMotdEndMessage(_serverName, nick);
	send(client->getSocket(), motdEnd.c_str(), motdEnd.length(), 0);
}