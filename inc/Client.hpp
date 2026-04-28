#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <string>
#include <unistd.h>
#include <set>
#include <ctime>

class Channel;

class Client
{
    public:

        Client(int socket);
        ~Client();

        int getSocket() const;
        void setSocket(int socket);

               /* PARTIE ENREGISTREMENT */

        bool isRegistered() const;
        void setRegistered(bool status);
        bool hasSentPass() const;
        void setSentPass(bool status);
        bool hasSentNick() const;
        void setSentNick(bool status);
        bool hasSentUser() const;
        void setSentUser(bool status);

               /* PARTIE STATUS */

        bool isOperator() const;
        void setOperator(bool status);

               /* PARTIE IDENTITE */

        const std::string &getNickname() const;
        void setNickname(const std::string &nickname);
        const std::string &getUsername() const;
        void setUsername(const std::string &username);
        const std::string &getHostname() const;
        void setHostname(const std::string &hostname);
        void setServername(const std::string &servername);
        const std::string &getRealname() const;
        void setRealname(const std::string &realname);

               /* PARTIE CHANNEL */

        void joinChannel(Channel *channel);
        void leaveChannel(Channel *channel);
        const std::set<Channel*> &getChannels() const;
        void clearChannels();

               /* PARTIE BUFFER POUR MESSAGE */

        std::string &getMessageBuffer();

    private:

        int _socket;

               /* PARTIE IDENTIFICATION CLIENT */

        std::string _nickname;
        std::string _username;
        std::string _hostname;
        std::string _servername;
        std::string _realname;
        std::string _messageBuffer;

               /* PARTIE CLIENT REGISTRATION STATES */

        bool _registered;
        bool _sentPass;
        bool _sentNick;
        bool _sentUser;
        bool _isOperator;

               /* PARTIE CLIENT CHANNELS */

        std::set<Channel*> _channels;
};

#endif