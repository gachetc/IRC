#ifndef SERVER_HPP
#define SERVER_HPP

#include "Client.hpp"
#include "IrcNumericReplies.hpp"
#include "IrcMessageBuilder.hpp"

#include <vector>
#include <string>
#include <cstring>
#include <netdb.h>
#include <arpa/inet.h>
#include <cstdio>
#include <sstream>
#include <csignal>
#include <cstdlib>
#include <unistd.h>
#include <fcntl.h>
#include <iostream>
#include <cerrno>
#include <cstring>
#include <stdint.h>
#include <map>
 
#define MAX_UINT16_BITS            UINT16_MAX
#define IPV4                       AF_INET
#define TCP                        SOCK_STREAM
#define GLOB_SOCK_OPT              SOL_SOCKET
#define REUSE_ADDR                 SO_REUSEADDR
#define ALL_ADDR                   INADDR_ANY
#define MAX_CONNEXIONS             SOMAXCONN
#define CTRL_C                     SIGINT
#define CTRL_Z                     SIGTSTP
#define INVITE_ONLY                'i'
#define TOPIC_OP_ONLY              't'
#define KEY                        'k'
#define OPERATOR                   'o'
#define USER_LIMIT                 'l'
#define IRC_BUFFER_SIZE            1024
#define MAX_MESSAGE_BUFFER_SIZE    8192
#define LOCALHOST                  "127.0.0.1"

class Client;

class Channel;

class Server
{
    public:

        static Server* instance;
        static bool shutdownRequested;

        Server(unsigned short port, const std::string &password);
        ~Server();

               /* PARTIE GESTION DU SERVEUR */

        void run();
        std::string & getServerIp();

               /* PARTIE INITIALISATION ET UTILITAIRES */

        void init();
        void processCommand(Client *client, const std::string &message);
        void removeClient(Client *client);
        void registerClient(Client *client);
        void sendMotd(Client *client);
        std::vector<std::string> split(const std::string &str, const std::string &delim);
        bool isValidNickname(const std::string &nickname);
        bool isValidUsername(const std::string &username);

               /* PARTIE GESTION DES COMMANDES */
        
        void handleNewConnection();
        void handleClientMessage(Client *client);
        void handlePassCommand(Client *client, const std::vector<std::string> &params);
        void handleNickCommand(Client *client, const std::vector<std::string> &params);
        void handleUserCommand(Client *client, const std::vector<std::string> &params);
        void handleJoinCommand(Client *client, const std::vector<std::string> &params);
        void handlePartCommand(Client *client, const std::vector<std::string> &params);
        void handlePrivmsgCommand(Client *client, const std::vector<std::string> &params);
        void handleModeCommand(Client *client, const std::vector<std::string> &params);
        void handleInviteCommand(Client *client, const std::vector<std::string> &params);
        void handleTopicCommand(Client *client, const std::vector<std::string> &params);
        void handleKickCommand(Client *client, const std::vector<std::string> &params);
        void handleCapCommand(Client *client, const std::vector<std::string> &params);

               /* PARTIE GESTION DES REPONSES ET MAINTENANCE */

        void sendNamesReply(Client *client, Channel *channel);
        static void handleSignal(int signal);
        void shutdown();

               /* PARTIE GESTION DU PING */

        std::string getBackgroundColorCode(int socket);
        void printClientInfo(int newSocket, const std::string& host);

    private:

               /* PARTIE DONNEES INTERNES */

        unsigned short _port;
        std::string _password;
        std::string _serverName;
        int _listenSocket;
        fd_set _masterSet;
        int _fdMax;
        std::map<std::string, Channel*> _channels;
        std::vector<Client*> _clients;
        std::string _serverIp;
        std::vector<Client*> _clientsToRemove;
};

#endif