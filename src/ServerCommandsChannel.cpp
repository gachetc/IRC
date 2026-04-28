#include "../inc/Server.hpp"
#include "../inc/Client.hpp"
#include "../inc/Channel.hpp"
#include "../inc/Colors.hpp"

void Server::sendNamesReply(Client *client, Channel *channel)
{
	std::string nickList;
	const std::vector<Client*> &clients = channel->getClients();

	for (size_t i = 0; i < clients.size(); ++i)
	{
		if (channel->isOperator(clients[i]))
			nickList += "@";
		nickList += clients[i]->getNickname() + " ";
	}

	if (client->getSocket() >= 0)
	{
		std::string namesReply = IrcMessageBuilder::buildNamesReply(_serverName, client->getNickname(), channel->getName(), nickList);
		send(client->getSocket(), namesReply.c_str(), namesReply.length(), 0);

		std::string endOfNames = IrcMessageBuilder::buildEndOfNamesMessage(_serverName, client->getNickname(), channel->getName());
		send(client->getSocket(), endOfNames.c_str(), endOfNames.length(), 0);
	}
}

void Server::handleJoinCommand(Client *client, const std::vector<std::string> &params)
{
    if (params.size() < 2)
    {
		std::string error = IrcMessageBuilder::buildNeedMoreParamsError(_serverName, "JOIN");
        send(client->getSocket(), error.c_str(), error.length(), 0);
        return;
    }

    std::vector<std::string> channelNames = split(params[1], ",");
    std::vector<std::string> keys;
    if (params.size() >= 3)
        keys = split(params[2], ",");

    for (size_t i = 0; i < channelNames.size(); ++i)
    {
        std::string channelName = channelNames[i];
        std::string key = "";
        if (i < keys.size())
            key = keys[i];

        if (channelName.empty() || channelName.length() > 50 ||
            (channelName[0] != '#' && channelName[0] != '&'))
        {
			std::string error = IrcMessageBuilder::buildBadChannelMaskError(_serverName, channelName);
            send(client->getSocket(), error.c_str(), error.length(), 0);
            continue;
        }

        bool invalidChannel = false;
        for (size_t j = 1; j < channelName.length(); ++j)
        {
            char c = channelName[j];
            if (c == ' ' || c == ',' || c == '\r' || c == '\n' || c == '\0' ||
                c == '\x07' || c < 32 || c > 126)
            {
                invalidChannel = true;
                break;
            }
        }

        if (invalidChannel)
        {
            std::string error = IrcMessageBuilder::buildBadChannelMaskError(_serverName, channelName);
            send(client->getSocket(), error.c_str(), error.length(), 0);
            continue;
        }

        Channel *channel = NULL;

        if (_channels.find(channelName) == _channels.end())
        {
            channel = new (std::nothrow) Channel(channelName);
            if (channel == NULL)
            {
                std::cerr << "Échec de l'allocation mémoire pour le canal " << channelName << "." << std::endl;
				continue;
            }

            try
            {
                _channels[channelName] = channel;
            }
            catch (const std::exception& e)
            {
                std::cerr << "Échec de l'ajout du canal dans la map : " << e.what() << std::endl;
                delete channel;
                continue;
            }
        }
        else
        {
            channel = _channels[channelName];
			const std::vector<Client*> &existingClients = channel->getClients();

			std::vector<Client*> clientsToRemove;
			for (size_t i = 0; i < existingClients.size(); ++i)
			{
				Client* existingClient = existingClients[i];
				if (existingClient->getSocket() < 0)
				{
					clientsToRemove.push_back(existingClient);
				}
			}

			for (size_t i = 0; i < clientsToRemove.size(); ++i)
			{
				channel->removeClient(clientsToRemove[i]);
			}

			if (channel->hasClient(client))
			{
				continue;
			}

            if (channel->hasMode('i') && !channel->isInvited(client))
            {
				std::string error = IrcMessageBuilder::buildInviteOnlyChannelError(_serverName, channelName);
                send(client->getSocket(), error.c_str(), error.length(), 0);
				continue;
            }

            if (channel->hasMode('k') && !channel->checkKey(key))
            {
				std::string error = IrcMessageBuilder::buildBadChannelKeyError(_serverName, channelName);
                send(client->getSocket(), error.c_str(), error.length(), 0);
                continue;
            }

            if (channel->isFull())
            {
				std::string error = IrcMessageBuilder::buildChannelIsFullError(_serverName, channelName);
                send(client->getSocket(), error.c_str(), error.length(), 0);
				continue;
            }
        }

        channel->addClient(client);
        client->joinChannel(channel);

		if (channel->getClients().size() == 1)
		{
			channel->addOperator(client);
		}
        channel->removeInvitation(client);

        std::string hostname = client->getHostname();
        if (hostname.empty())
            hostname = LOCALHOST;

		std::string joinMsg = IrcMessageBuilder::buildJoinMessage(client->getNickname(), client->getUsername(), hostname, channelName);


               /* LOG SERVEUR DANS LE TERMINAL */

        std::cout << "\nCmd Join send by " << getBackgroundColorCode(client->getSocket()) << joinMsg << NC << CLEAR_LINE;

        const std::vector<Client*> &channelClients = channel->getClients();
        for (size_t j = 0; j < channelClients.size(); ++j)
        {
            if (channelClients[j]->getSocket() >= 0)
            {
                send(channelClients[j]->getSocket(), joinMsg.c_str(), joinMsg.length(), 0);
            }
        }

        if (client->getSocket() >= 0)
        {
            if (channel->hasTopic())
            {
                std::string topicMsg = IrcMessageBuilder::buildTopicReply(_serverName, client->getNickname(), channelName, channel->getTopic());
                send(client->getSocket(), topicMsg.c_str(), topicMsg.length(), 0);
            }
            else
            {
                std::string noTopicMsg = IrcMessageBuilder::buildNoTopicReply(_serverName, client->getNickname(), channelName);
                send(client->getSocket(), noTopicMsg.c_str(), noTopicMsg.length(), 0);
            }

            sendNamesReply(client, channel);
        }
    }
}

void Server::handlePartCommand(Client *client, const std::vector<std::string> &params)
{
    if (params.size() < 2)
    {
		std::string error = IrcMessageBuilder::buildNeedMoreParamsError(_serverName, "PART");
        send(client->getSocket(), error.c_str(), error.length(), 0);
        return;
    }

    std::vector<std::string> channelNames = split(params[1], ",");

    for (size_t i = 0; i < channelNames.size(); ++i)
    {
        std::string channelName = channelNames[i];

        if (_channels.find(channelName) == _channels.end())
        {
            std::string error = IrcMessageBuilder::buildNoSuchChannelError(_serverName, channelName);
            send(client->getSocket(), error.c_str(), error.length(), 0);
            continue;
        }

        Channel *channel = _channels[channelName];
        if (!channel->hasClient(client))
        {
            std::string error = IrcMessageBuilder::buildNotOnChannelError(_serverName, channelName);
            send(client->getSocket(), error.c_str(), error.length(), 0);
            continue;
        }

        std::string hostname = client->getHostname();
        if (hostname.empty())
            hostname = LOCALHOST;
		std::string partMsg = IrcMessageBuilder::buildPartMessage(client->getNickname(), client->getUsername(), hostname, channelName);

        std::cout << NC << "\nCmd PART send by " << getBackgroundColorCode(client->getSocket()) << ":" << partMsg << NC << CLEAR_LINE;

        const std::vector<Client*> &channelClients = channel->getClients();
        for (size_t j = 0; j < channelClients.size(); ++j)
        {
            if (channelClients[j]->getSocket() >= 0)
            {
                send(channelClients[j]->getSocket(), partMsg.c_str(), partMsg.length(), 0);
            }
        }

        bool wasOperator = channel->isOperator(client);

        channel->removeClient(client);
        client->leaveChannel(channel);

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

                std::cout << "NEW OPERATOR: " << newOp->getNickname()
                          << " promoted to operator in " << channelName << std::endl;

                std::string modeMsg = IrcMessageBuilder::buildModeChangeMessage(
                    _serverName, "server", getServerIp(), channelName, "+o " + newOp->getNickname()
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
            _channels.erase(channelName);
            delete channel;
        }
    }
}

void Server::handlePrivmsgCommand(Client *client, const std::vector<std::string> &params)
{
	if (params.size() < 3)
	{
		std::string error = IrcMessageBuilder::buildNeedMoreParamsError(_serverName, "PRIVMSG");
		send(client->getSocket(), error.c_str(), error.length(), 0);
		return;
	}

	std::string target = params[1];
	std::string message;

	if (params.size() > 2)
	{
		message = params[2];
		if (!message.empty() && message[0] == ':')
			message = message.substr(1);

		for (size_t i = 3; i < params.size(); ++i)
		{
			message += " " + params[i];
		}
	}

	std::string fullMsg = ":" + client->getNickname() + " PRIVMSG " + target + " :" + message + "\r\n";
	if (target[0] == '#' || target[0] == '&')
	{
		if (_channels.find(target) == _channels.end())
		{
			std::string error = IrcMessageBuilder::buildNoSuchChannelError(_serverName, target);
			send(client->getSocket(), error.c_str(), error.length(), 0);
			return;
		}

		Channel *channel = _channels[target];
		if (!channel->hasClient(client))
		{
			std::string error = IrcMessageBuilder::buildCannotSendToChannelError(_serverName, client->getNickname(), target);
			send(client->getSocket(), error.c_str(), error.length(), 0);
			return;
		}

		const std::vector<Client*> &channelClients = channel->getClients();
		for (size_t i = 0; i < channelClients.size(); ++i)
		{
			if (channelClients[i] != client && channelClients[i]->getSocket() >= 0)
				send(channelClients[i]->getSocket(), fullMsg.c_str(), fullMsg.length(), 0);
		}
	}

	else
	{
		Client *targetClient = NULL;
		for (size_t i = 0; i < _clients.size(); ++i)
		{
			if (_clients[i]->getNickname() == target)
			{
				targetClient = _clients[i];
				break;
			}
		}

		if (!targetClient)
		{
			std::string error = IrcMessageBuilder::buildNoSuchNickError(_serverName, target);
			send(client->getSocket(), error.c_str(), error.length(), 0);
			return;
		}

		if (targetClient->getSocket() >= 0)
		{
			send(targetClient->getSocket(), fullMsg.c_str(), fullMsg.length(), 0);
		}
		else
		{
			std::cout << "PRIVMSG FAILED: Target " << target << " has invalid socket (" << targetClient->getSocket() << ")" << std::endl;
		}
	}
}

void Server::handleModeCommand(Client *client, const std::vector<std::string> &params)
{
	if (params.size() < 2)
	{
        std::string error = IrcMessageBuilder::buildNeedMoreParamsError(_serverName, "MODE");
		send(client->getSocket(), error.c_str(), error.length(), 0);
		return;
	}

	std::string channelName = params[1];

	if (_channels.find(channelName) == _channels.end())
	{
		std::string error = IrcMessageBuilder::buildNoSuchChannelError(_serverName, channelName);
		send(client->getSocket(), error.c_str(), error.length(), 0);
		return;
	}

	Channel *channel = _channels[channelName];

	if (params.size() == 2)
	{
		std::string modes = "+";
		std::string modeParams;

		if (channel->hasMode('i')) modes += "i";
		if (channel->hasMode('t')) modes += "t";
		if (channel->hasMode('k'))
		{
			modes += "k";
			if (!modeParams.empty()) modeParams += " ";
			modeParams += channel->getKey();
		}
		if (channel->hasMode('l'))
		{
			modes += "l";
			std::ostringstream oss;
			oss << channel->getUserLimit();
			if (!modeParams.empty()) modeParams += " ";
			modeParams += oss.str();
		}
		std::string response = IrcMessageBuilder::buildChannelModeIsResponse(_serverName, client->getNickname(), channelName, modes, modeParams);
		send(client->getSocket(), response.c_str(), response.length(), 0);
		return;
	}

	std::string modeString = params[2];
	size_t paramIndex = 3;
	bool adding = true;
	std::string effectiveModeString = "";
	std::string processedModes = "";
	bool lastWasAdding = true;

	for (size_t i = 0; i < modeString.length(); ++i)
	{
		char modeChar = modeString[i];

		if (modeChar == '+')
		{
			adding = true;
		}
		else if (modeChar == '-')
		{
			adding = false;
		}
		else if (modeChar == 'i' || modeChar == 't')
		{
			std::string currentDirection = adding ? "+" : "-";
			std::string modeKey = currentDirection + std::string(1, modeChar);
			if (processedModes.find(modeKey) != std::string::npos)
				continue;
			if (!channel->isOperator(client))
			{
				std::string error = IrcMessageBuilder::buildChannelOperatorNeededError(_serverName, client->getNickname(), channelName);
				send(client->getSocket(), error.c_str(), error.length(), 0);
				return;
			}

			if (adding)
				channel->setMode(modeChar);
			else
				channel->unsetMode(modeChar);

			if (adding != lastWasAdding || effectiveModeString.empty())
			{
				effectiveModeString += adding ? "+" : "-";
				lastWasAdding = adding;
			}
			effectiveModeString += modeChar;
			processedModes += modeKey;
		}
		else if (modeChar == 'k')
		{
			std::string currentDirection = adding ? "+" : "-";
			std::string modeKey = currentDirection + std::string(1, modeChar);
			if (processedModes.find(modeKey) != std::string::npos)
				continue;
			if (!channel->isOperator(client))
			{
				std::string error = IrcMessageBuilder::buildChannelOperatorNeededError(_serverName, client->getNickname(), channelName);
				send(client->getSocket(), error.c_str(), error.length(), 0);
				return;
			}

			if (adding)
			{
				if (params.size() <= paramIndex)
				{
        			std::string error = IrcMessageBuilder::buildNeedMoreParamsError(_serverName, "MODE");
					send(client->getSocket(), error.c_str(), error.length(), 0);
					return;
				}
				std::string key = params[paramIndex++];
				channel->setKey(key);
				if (adding != lastWasAdding || effectiveModeString.empty())
				{
					effectiveModeString += "+";
					lastWasAdding = true;
				}
				effectiveModeString += modeChar;
			}
			else
			{
				channel->unsetKey();
				if (adding != lastWasAdding || effectiveModeString.empty())
				{
					effectiveModeString += "-";
					lastWasAdding = false;
				}
				effectiveModeString += modeChar;
			}
			processedModes += modeKey;
		}
		else if (modeChar == 'l')
		{
			std::string currentDirection = adding ? "+" : "-";
			std::string modeKey = currentDirection + std::string(1, modeChar);
			if (processedModes.find(modeKey) != std::string::npos)
				continue;
			if (!channel->isOperator(client))
			{
				std::string error = IrcMessageBuilder::buildChannelOperatorNeededError(_serverName, client->getNickname(), channelName);
				send(client->getSocket(), error.c_str(), error.length(), 0);
				return;
			}

			if (adding)
			{
				if (params.size() <= paramIndex)
				{
        			std::string error = IrcMessageBuilder::buildNeedMoreParamsError(_serverName, "MODE");
					send(client->getSocket(), error.c_str(), error.length(), 0);
					return;
				}

				int limit = atoi(params[paramIndex++].c_str());
				channel->setUserLimit(limit);
				if (adding != lastWasAdding || effectiveModeString.empty())
				{
					effectiveModeString += "+";
					lastWasAdding = true;
				}
				effectiveModeString += modeChar;
			}
			else
			{
				channel->unsetUserLimit();
				if (adding != lastWasAdding || effectiveModeString.empty())
				{
					effectiveModeString += "-";
					lastWasAdding = false;
				}
				effectiveModeString += modeChar;
			}
			processedModes += modeKey;
		}
		else if (modeChar == 'o')
		{
			if (!channel->isOperator(client))
			{
				std::string error = IrcMessageBuilder::buildChannelOperatorNeededError(_serverName, client->getNickname(), channelName);
				send(client->getSocket(), error.c_str(), error.length(), 0);
				return;
			}
			if (params.size() <= paramIndex)
			{
        		std::string error = IrcMessageBuilder::buildNeedMoreParamsError(_serverName, "MODE");
				send(client->getSocket(), error.c_str(), error.length(), 0);
				return;
			}

			std::string nick = params[paramIndex++];
			Client *targetClient = NULL;

			for (size_t j = 0; j < _clients.size(); ++j)
			{
				if (_clients[j]->getNickname() == nick)
				{
					targetClient = _clients[j];
					break;
				}
			}

			if (!targetClient)
			{
				std::string error = IrcMessageBuilder::buildNoSuchNickError(_serverName, nick);
				send(client->getSocket(), error.c_str(), error.length(), 0);
				return;
			}

			if (!channel->hasClient(targetClient))
			{
				std::string error = IrcMessageBuilder::buildUserNotInChannelError(_serverName, client->getNickname(), channelName);
				send(client->getSocket(), error.c_str(), error.length(), 0);
				return;
			}

			if (adding)
				channel->addOperator(targetClient);
			else
				channel->removeOperator(targetClient);

			if (adding != lastWasAdding || effectiveModeString.empty())
			{
				effectiveModeString += adding ? "+" : "-";
				lastWasAdding = adding;
			}
			effectiveModeString += modeChar;
		}
		else if (modeChar == 'b')
		{
			// Mode 'b' (banlist) n'est pas supporté, on l'ignore silencieusement
			// Les clients IRC comme irssi demandent souvent MODE +b lors de la connexion
			continue;
		}
		else
		{
			std::string error = IrcMessageBuilder::buildUnknownModeError(_serverName, client->getNickname(), modeChar);
			send(client->getSocket(), error.c_str(), error.length(), 0);
			return;
		}
	}

	if (!effectiveModeString.empty())
	{
		std::string hostname = client->getHostname();
		if (hostname.empty())
			hostname = LOCALHOST;
		std::string modeChangeMsg = IrcMessageBuilder::buildModeChangeMessage(client->getNickname(), client->getUsername(), hostname, channelName, effectiveModeString);
		for (size_t i = 3; i < paramIndex; ++i)
		{
			modeChangeMsg += " " + params[i];
		}

		modeChangeMsg += "\r\n";

		const std::vector<Client*> &channelClients = channel->getClients();
		for (size_t i = 0; i < channelClients.size(); ++i)
		{
			if (channelClients[i]->getSocket() >= 0)
			{
				send(channelClients[i]->getSocket(), modeChangeMsg.c_str(), modeChangeMsg.length(), 0);
			}
		}
	}
}

void Server::handleInviteCommand(Client *client, const std::vector<std::string> &params)
{
	if (params.size() < 3)
	{
		std::string error = IrcMessageBuilder::buildNeedMoreParamsError(_serverName, "INVITE");
		send(client->getSocket(), error.c_str(), error.length(), 0);
		return;
	}

	std::string targetNick = params[1];
	std::string channelName = params[2];

	if (_channels.find(channelName) == _channels.end())
	{
		std::string error = IrcMessageBuilder::buildNoSuchChannelError(_serverName, channelName);
		send(client->getSocket(), error.c_str(), error.length(), 0);
		return;
	}

	Channel *channel = _channels[channelName];
	if (!channel->hasClient(client))
	{
		std::string error = IrcMessageBuilder::buildNotOnChannelError(_serverName, channelName);
		send(client->getSocket(), error.c_str(), error.length(), 0);
		return;
	}

	if (channel->hasMode('i') && !channel->isOperator(client))
	{
		std::string error = IrcMessageBuilder::buildChannelOperatorNeededError(_serverName, client->getNickname(), channelName);
		send(client->getSocket(), error.c_str(), error.length(), 0);
		return;
	}

	Client *targetClient = NULL;
	for (size_t i = 0; i < _clients.size(); ++i)
	{
		if (_clients[i]->getNickname() == targetNick)
		{
			targetClient = _clients[i];
			break;
		}
	}

	if (!targetClient)
	{
		std::string error = IrcMessageBuilder::buildNoSuchNickError(_serverName, targetNick);
		send(client->getSocket(), error.c_str(), error.length(), 0);
		return;
	}

	if (channel->hasClient(targetClient))
	{
		std::string error = IrcMessageBuilder::buildUserOnChannelError(_serverName, targetNick, channelName);
		send(client->getSocket(), error.c_str(), error.length(), 0);
		return;
	}

	channel->inviteClient(targetClient);

	std::string hostname = client->getHostname();
	if (hostname.empty())
		hostname = LOCALHOST;
	std::string inviteMsg = IrcMessageBuilder::buildInviteMessage(client->getNickname(), client->getUsername(), hostname, targetNick, channelName);
	send(targetClient->getSocket(), inviteMsg.c_str(), inviteMsg.length(), 0);

	std::string reply = IrcMessageBuilder::buildInvitingReply(_serverName, client->getNickname(), targetNick, channelName);
	send(client->getSocket(), reply.c_str(), reply.length(), 0);
}

void Server::handleTopicCommand(Client *client, const std::vector<std::string> &params)
{
	if (params.size() < 2)
	{
		std::string error = IrcMessageBuilder::buildNeedMoreParamsError(_serverName, "TOPIC");
		send(client->getSocket(), error.c_str(), error.length(), 0);
		return;
	}

	std::string channelName = params[1];
	if (_channels.find(channelName) == _channels.end())
	{
		std::string error = IrcMessageBuilder::buildNoSuchChannelError(_serverName, channelName);
		send(client->getSocket(), error.c_str(), error.length(), 0);
		return;
	}

	Channel *channel = _channels[channelName];
	if (!channel->hasClient(client))
	{
		std::string error = IrcMessageBuilder::buildNotOnChannelError(_serverName, channelName);
		send(client->getSocket(), error.c_str(), error.length(), 0);

		return;
	}

	if (params.size() == 2)
	{
		if (channel->hasTopic())
		{
			std::string response = IrcMessageBuilder::buildTopicReply(_serverName, client->getNickname(), channelName, channel->getTopic());
			send(client->getSocket(), response.c_str(), response.length(), 0);
		}

		else
		{
			std::string response = IrcMessageBuilder::buildNoTopicReply(_serverName, client->getNickname(), channelName);
			send(client->getSocket(), response.c_str(), response.length(), 0);
		}
		return;
	}

	if (channel->hasMode('t') && !channel->isOperator(client))
	{
		std::string error = IrcMessageBuilder::buildChannelOperatorNeededError(_serverName, client->getNickname(), channelName);
		send(client->getSocket(), error.c_str(), error.length(), 0);
		return;
	}

	std::string topic = params[2];
	if (topic[0] == ':')
		topic = topic.substr(1);
	for (size_t i = 3; i < params.size(); ++i)
	{
		topic += " " + params[i];
	}

	channel->setTopic(topic);

	std::string hostname = client->getHostname();
	if (hostname.empty())
		hostname = LOCALHOST;
	std::string topicMsg = IrcMessageBuilder::buildTopicMessage(client->getNickname(), client->getUsername(), hostname, channelName, topic);
	const std::vector<Client*> &channelClients = channel->getClients();
	for (size_t i = 0; i < channelClients.size(); ++i)
	{
		if (channelClients[i]->getSocket() >= 0)
		{
			send(channelClients[i]->getSocket(), topicMsg.c_str(), topicMsg.length(), 0);
		}
	}
}

void Server::handleKickCommand(Client *client, const std::vector<std::string> &params)
{
	if (params.size() < 3)
	{
		std::string error = IrcMessageBuilder::buildNeedMoreParamsError(_serverName, "KICK");
		send(client->getSocket(), error.c_str(), error.length(), 0);
		return;
	}

	std::string channelName = params[1];
	std::string targetNick = params[2];
	std::string comment = client->getNickname();
	if (params.size() >= 4)
	{
		comment = params[3];
		if (comment[0] == ':')
			comment = comment.substr(1);
		for (size_t i = 4; i < params.size(); ++i)
		{
			comment += " " + params[i];
		}
	}

	if (_channels.find(channelName) == _channels.end())
	{
		std::string error = IrcMessageBuilder::buildNoSuchChannelError(_serverName, channelName);
		send(client->getSocket(), error.c_str(), error.length(), 0);
		return;
	}

	Channel *channel = _channels[channelName];
	if (!channel->hasClient(client))
	{
		std::string error = IrcMessageBuilder::buildNotOnChannelError(_serverName, channelName);
		send(client->getSocket(), error.c_str(), error.length(), 0);
		return;
	}

	if (!channel->isOperator(client))
	{
		std::string error = IrcMessageBuilder::buildChannelOperatorNeededError(_serverName, client->getNickname(), channelName);
		send(client->getSocket(), error.c_str(), error.length(), 0);
		return;
	}

	Client *targetClient = NULL;
	for (size_t i = 0; i < _clients.size(); ++i)
	{
		if (_clients[i]->getNickname() == targetNick)
		{
			targetClient = _clients[i];
			break;
		}
	}

	if (!targetClient)
	{
		std::string error = IrcMessageBuilder::buildNoSuchNickError(_serverName, targetNick);
		send(client->getSocket(), error.c_str(), error.length(), 0);
		return;
	}

	if (!channel->hasClient(targetClient))
	{
		std::string error = IrcMessageBuilder::buildUserNotInChannelError(_serverName, client->getNickname(), channelName);
		send(client->getSocket(), error.c_str(), error.length(), 0);
		return;
	}

	std::string hostname = client->getHostname();
	if (hostname.empty())
		hostname = LOCALHOST;
	std::string kickMsg = IrcMessageBuilder::buildKickMessage(client->getNickname(), client->getUsername(), hostname, channelName, targetNick, comment);
	const std::vector<Client*> &channelClients = channel->getClients();
	for (size_t i = 0; i < channelClients.size(); ++i)
	{
		if (channelClients[i]->getSocket() >= 0)
		{
			send(channelClients[i]->getSocket(), kickMsg.c_str(), kickMsg.length(), 0);
		}
	}

	bool wasOperator = channel->isOperator(targetClient);

	channel->removeClient(targetClient);
	targetClient->leaveChannel(channel);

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

			std::cout << "NEW OPERATOR (KICK): " << newOp->getNickname()
					  << " promoted to operator in " << channelName << std::endl;

			std::string modeMsg = IrcMessageBuilder::buildModeChangeMessage(
				_serverName, "server", getServerIp(), channelName, "+o " + newOp->getNickname()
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
		_channels.erase(channelName);
		delete channel;
	}
}
