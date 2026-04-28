#include "../inc/Client.hpp"
#include "../inc/Channel.hpp"

Client::Client(int socket)
    : _socket(socket), _nickname(""), _username(""), _hostname(""), _servername(""),
        _realname(""), _messageBuffer(""), _registered(false), _sentPass(false),
        _sentNick(false), _sentUser(false), _isOperator(false)
{
}

Client::~Client()
{
    if (_socket >= 0)
    {
        close(_socket);
        _socket = -1;
    }
    _channels.clear();
}

int Client::getSocket() const
{
    return _socket;
}

void Client::setSocket(int socket)
{
    _socket = socket;
}

bool Client::isRegistered() const
{
    return _registered;
}

void Client::setRegistered(bool status)
{
    _registered = status;
}

bool Client::hasSentPass() const
{
    return _sentPass;
}

void Client::setSentPass(bool status)
{
    _sentPass = status;
}

std::string& Client::getMessageBuffer()
{ 
    return _messageBuffer; 
}

bool Client::hasSentNick() const
{
    return _sentNick;
}

void Client::setSentNick(bool status)
{
    _sentNick = status;
}

bool Client::hasSentUser() const
{
    return _sentUser;
}

void Client::setSentUser(bool status)
{
    _sentUser = status;
}

const std::string &Client::getNickname() const
{
    return _nickname;
}

void Client::setNickname(const std::string &nickname)
{
    _nickname = nickname;
}

const std::string &Client::getUsername() const
{
    return _username;
}

void Client::setUsername(const std::string &username)
{
    _username = username;
}

const std::string &Client::getHostname() const
{
    return _hostname;
}

void Client::setHostname(const std::string &hostname)
{
    _hostname = hostname;
}

void Client::setServername(const std::string &servername)
{
    _servername = servername;
}

const std::string &Client::getRealname() const
{
    return _realname;
}

void Client::setRealname(const std::string &realname)
{
    _realname = realname;
}

void Client::joinChannel(Channel *channel)
{
    _channels.insert(channel);
}

void Client::leaveChannel(Channel *channel)
{
    _channels.erase(channel);
}

const std::set<Channel*> &Client::getChannels() const
{
    return _channels;
}

bool Client::isOperator() const
{
    return _isOperator;
}

void Client::setOperator(bool status)
{
    _isOperator = status;
}

void Client::clearChannels()
{
    _channels.clear();
}