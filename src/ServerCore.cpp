#include "../inc/Server.hpp"
#include "../inc/Client.hpp"
#include "../inc/Channel.hpp"
#include "../inc/Colors.hpp"

Server* Server::instance = NULL;
bool Server::shutdownRequested = false;

void Server::handleSignal(int signal)
{
	if (signal == CTRL_C || signal == CTRL_Z)
	{
		Server::shutdownRequested = true;
	}
}

void Server::shutdown()
{
	for (std::map<std::string, Channel*>::iterator it = _channels.begin(); it != _channels.end(); ++it)
	{
		std::vector<Client*> channelClients = it->second->getClients();
		for (std::vector<Client*>::iterator clientIt = channelClients.begin(); clientIt != channelClients.end(); ++clientIt)
		{
			it->second->removeClient(*clientIt);
			(*clientIt)->leaveChannel(it->second);
		}
		delete it->second;
	}
	_channels.clear();

	for (std::vector<Client*>::iterator it = _clients.begin(); it != _clients.end(); ++it)
	{
		delete *it;
	}
	_clients.clear();

	for (std::vector<Client*>::iterator it = _clientsToRemove.begin(); it != _clientsToRemove.end(); ++it)
	{
		delete *it;
	}
	_clientsToRemove.clear();

	std::vector<Client*>().swap(_clients);
	std::vector<Client*>().swap(_clientsToRemove);

	if (_listenSocket >= 0)
	{
		close(_listenSocket);
		_listenSocket = -1;
	}

	FD_ZERO(&_masterSet);
	_fdMax = 0;
	instance = NULL;
}

Server::Server(unsigned short port, const std::string &password)
: _port(port), _password(password), _serverName("ircserv"), _listenSocket(-1), _fdMax(0)
{
	instance = this;
	struct sigaction sa;
	sa.sa_handler = &Server::handleSignal;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;

	if (sigaction(CTRL_C, &sa, NULL) == -1 || sigaction(CTRL_Z, &sa, NULL) == -1)
		throw std::runtime_error("Erreur lors de la configuration du signal SIGINT.");
	init();
}

Server::~Server()
{
	if (_listenSocket >= 0)
	{
		close(_listenSocket);
		_listenSocket = -1;
	}
}

void Server::init()
{
	_listenSocket = socket(IPV4, TCP, 0);
	if (_listenSocket < 0)
		throw std::runtime_error("Erreur lors de la création du socket d'écoute.");

	if (fcntl(_listenSocket, F_SETFL, O_NONBLOCK) == -1)
		throw std::runtime_error("Erreur lors de la configuration du socket en mode non-bloquant.");

	int opt = 1;
	if (setsockopt(_listenSocket, GLOB_SOCK_OPT, REUSE_ADDR, &opt, sizeof(opt)) < 0)
		throw std::runtime_error("Erreur lors de la configuration du socket.");

	sockaddr_in serverAddr;
	std::memset(&serverAddr, 0, sizeof(serverAddr));

	serverAddr.sin_family = IPV4;
	serverAddr.sin_addr.s_addr = ALL_ADDR;
	serverAddr.sin_port = htons(_port);

	if (bind(_listenSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0)
		throw std::runtime_error("Erreur lors de la liaison du socket : " + std::string(strerror(errno)));

	if (listen(_listenSocket, MAX_CONNEXIONS) < 0)
		throw std::runtime_error("Erreur lors de l'écoute sur le socket.");

	FD_ZERO(&_masterSet);
	FD_SET(_listenSocket, &_masterSet);
	_fdMax = _listenSocket;
    _serverIp = LOCALHOST;

    std::cout << "Serveur IRC démarré sur " << _serverIp << ":" << _port << std::endl;
}

void Server::run()
{
	while (!Server::shutdownRequested)
	{
		fd_set readSet = _masterSet;
		struct timeval timeout;

		timeout.tv_sec = 1;
		timeout.tv_usec = 0;

		int selectResult = select(_fdMax + 1, &readSet, NULL, NULL, &timeout);
		if (selectResult < 0)
		{
			continue;
		}

		if (selectResult == 0)
			continue;

		for (int fd = 0; fd <= _fdMax; ++fd)
		{
			if (FD_ISSET(fd, &readSet))
			{
				if (fd == _listenSocket)
				{
					handleNewConnection();
				}
				else
				{
					Client *client = NULL;
					for (std::vector<Client*>::iterator it = _clients.begin(); it != _clients.end(); ++it)
					{
						if ((*it)->getSocket() == fd)
						{
							client = *it;
							break;
						}
					}

					if (client)
						handleClientMessage(client);
				}
			}
		}

		for (std::vector<Client*>::iterator it = _clientsToRemove.begin(); it != _clientsToRemove.end(); ++it)
		{
			delete *it;
		}
		_clientsToRemove.clear();
	}

	if (Server::shutdownRequested)
	{
		std::cout << "\nArrêt du serveur demandé, fermeture propre..." << std::endl;
		shutdown();
	}
}

std::string Server::getBackgroundColorCode(int socket)
{
	const std::string backgroundColors[] =
	{
		std::string(BRIGHT_WHITE) + BG_RED,    
		std::string(BRIGHT_WHITE) + BG_GREEN,  
		std::string(BRIGHT_WHITE) + BG_YELLOW, 
		std::string(BRIGHT_WHITE) + BG_BLUE,   
		std::string(BRIGHT_WHITE) + BG_MAGENTA,
		std::string(BRIGHT_WHITE) + BG_CYAN, 
		std::string(GREY) + BG_WHITE  
	};

	int colorIndex = socket % 7;
	return backgroundColors[colorIndex];
}

void Server::printClientInfo(int newSocket, const std::string& host)
{
	std::string colorCode = getBackgroundColorCode(newSocket);
	std::cout << colorCode
			  << "\nClient " << newSocket << ", IP " << host
			  << "." << std::endl
			  << std::endl << "PASS : mot de passe" << std::endl << "NICK : surnom" << std::endl << "USER : nom_utilisateur * * : nom_complet" << std::endl
			  << NC << CLEAR_LINE << std::endl;
}

std::string & Server::getServerIp()
{
	return _serverIp;
}