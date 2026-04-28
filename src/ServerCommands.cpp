#include "../inc/Server.hpp"
#include "../inc/Client.hpp"
#include "../inc/Channel.hpp"
#include "../inc/Colors.hpp"

void Server::processCommand(Client *client, const std::string &message)
{
    if (client->getSocket() < 0)
    {
        std::cout << "Tentative de traitement de commande sur un client avec socket fermé, commande ignorée." << std::endl;
        return;
    }

	std::vector<std::string> tokens = split(message, " ");

	if (tokens.empty())
		return;

	std::string command = tokens[0];
	std::transform(command.begin(), command.end(), command.begin(), ::toupper);

	if (command == "CAP")
		handleCapCommand(client, tokens);
	else if (command == "PASS")
		handlePassCommand(client, tokens);
	else if (command == "NICK")
		handleNickCommand(client, tokens);
	else if (command == "QUIT")
		removeClient(client);
	else if (command == "USER")
		handleUserCommand(client, tokens);
	else if (command == "PING")
	{
		std::string token = (tokens.size() > 1 && !tokens[1].empty()) ? tokens[1] : _serverName;
		std::string response = ":" + _serverName + " PONG :" + token + "\r\n";
		send(client->getSocket(), response.c_str(), response.length(), 0);
	}
	else if (command == "PONG")
	{
		// Ignorer - réception de PONG suffit à prouver l'activité du client
	}
	else if (!client->isRegistered())
	{
		std::string error = IrcMessageBuilder::buildNotRegisteredError(_serverName);
		send(client->getSocket(), error.c_str(), error.length(), 0);
	}
	else if (command == "JOIN")
		handleJoinCommand(client, tokens);
	else if (command == "PART")
		handlePartCommand(client, tokens);
	else if (command == "PRIVMSG")
		handlePrivmsgCommand(client, tokens);
	else if (command == "MODE")
		handleModeCommand(client, tokens);
	else if (command == "INVITE")
		handleInviteCommand(client, tokens);
	else if (command == "TOPIC")
		handleTopicCommand(client, tokens);
	else if (command == "KICK")
		handleKickCommand(client, tokens);
	else
	{
		std::string error = IrcMessageBuilder::buildUnknownCommandError(_serverName, command);
		send(client->getSocket(), error.c_str(), error.length(), 0);
	}
	registerClient(client);
}

std::vector<std::string> Server::split(const std::string &str, const std::string &delim)
{
	std::vector<std::string> tokens;
	size_t prev = 0, pos = 0;

	do
	{
		pos = str.find(delim, prev);

		if (pos == std::string::npos)
			pos = str.length();

		std::string token = str.substr(prev, pos - prev);
		if (!token.empty())
			tokens.push_back(token);

		prev = pos + delim.length();
	}
	while (pos < str.length() && prev < str.length());

	return tokens;
}