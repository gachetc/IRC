#include "../inc/Channel.hpp"
#include "../inc/Client.hpp"
#include "../inc/Colors.hpp"

Channel::Channel(const std::string &name)
: _name(name), _userLimit(0), _hasTopic(false)
{}

Channel::~Channel()
{
    _clients.clear();
}

const std::string &Channel::getName() const
{
    return _name;
}

void Channel::addClient(Client *client)
{
    if (!hasClient(client))
        _clients.push_back(client);
}

void Channel::removeClient(Client *client)
{
    _clients.erase(std::remove(_clients.begin(), _clients.end(), client), _clients.end());
    _operators.erase(client);
    _invitedClients.erase(client);
}

bool Channel::hasClient(Client *client) const
{
    return std::find(_clients.begin(), _clients.end(), client) != _clients.end();
}

const std::vector<Client*> &Channel::getClients() const
{
    return _clients;
}

void Channel::setMode(char mode)
{
    _modes.insert(mode);
}

void Channel::unsetMode(char mode)
{
    _modes.erase(mode);
}

bool Channel::hasMode(char mode) const
{
    return _modes.find(mode) != _modes.end();
}

void Channel::setKey(const std::string &key)
{
    _key = key;
    setMode('k');
}

void Channel::unsetKey()
{
    _key.clear();
    unsetMode('k');
}

bool Channel::checkKey(const std::string &key) const
{
    return _key == key;
}

bool Channel::hasKey() const
{
    return hasMode('k');
}

void Channel::setUserLimit(int limit)
{
    _userLimit = limit;
    setMode('l');
}

void Channel::unsetUserLimit()
{
    _userLimit = 0;
    unsetMode('l');
}

int Channel::getUserLimit() const
{
    return _userLimit;
}

bool Channel::isFull() const
{
    return hasMode('l') && static_cast<int>(_clients.size()) >= _userLimit;
}

void Channel::addOperator(Client *client)
{
    _operators.insert(client);
}

void Channel::removeOperator(Client *client)
{
    _operators.erase(client);
}

bool Channel::isOperator(Client *client) const
{
    return _operators.find(client) != _operators.end();
}

void Channel::inviteClient(Client *client)
{
    _invitedClients.insert(client);
}

bool Channel::isInvited(Client *client) const
{
    return _invitedClients.find(client) != _invitedClients.end();
}

void Channel::removeInvitation(Client *client)
{
    _invitedClients.erase(client);
}

void Channel::setTopic(const std::string &topic)
{
    _topic = topic;
    _hasTopic = true;
}

const std::string &Channel::getTopic() const
{
    return _topic;
}

bool Channel::hasTopic() const
{
    return _hasTopic;
}

const std::string & Channel::getKey() const
{
    return _key;
}