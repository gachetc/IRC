#ifndef CHANNEL_HPP
#define CHANNEL_HPP

#include <string>
#include <vector>
#include <set>
#include <map>
#include <algorithm>
#include <iostream>

class Client;
class Channel
{
    public:

        Channel(const std::string &name);
        ~Channel();

        const std::string &getName() const;


               /* PARTIE CLIENT */

        void addClient(Client *client);
        void removeClient(Client *client);
        bool hasClient(Client *client) const;
        const std::vector<Client*> &getClients() const;


               /* PARTIE MODE */

        void setMode(char mode);
        void unsetMode(char mode);
        bool hasMode(char mode) const;


               /* PARTIE KEY */

        void setKey(const std::string &key);
        void unsetKey();
        bool checkKey(const std::string &key) const;
        bool hasKey() const;
        const std::string &getKey() const;


               /* PARTIE LIMIT */

        void setUserLimit(int limit);
        void unsetUserLimit();
        int getUserLimit() const;
        bool isFull() const;


               /* PARTIE OPERATOR */

        void addOperator(Client *client);
        void removeOperator(Client *client);
        bool isOperator(Client *client) const;


               /* PARTIE INVITE */

        void inviteClient(Client *client);
        bool isInvited(Client *client) const;
        void removeInvitation(Client *client);

               /* PARTIE TOPIC */

        void setTopic(const std::string &topic);
        const std::string &getTopic() const;
        bool hasTopic() const;

        
    private:

        std::string _name;
        std::vector<Client*> _clients;
        std::set<char> _modes;
        std::string _key;
        int _userLimit;
        std::set<Client*> _operators;
        std::set<Client*> _invitedClients;
        std::string _topic;
        bool _hasTopic;
};

#endif