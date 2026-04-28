#include "../inc/IrcMessageBuilder.hpp"
#include "../inc/Colors.hpp"

std::string IrcMessageBuilder::truncateAndAppend(const std::string& message) 
{
    const size_t maxLength = 510;
    if (message.length() > maxLength) 
    {
        return message.substr(0, maxLength) + "\r\n";
    }
    return message + "\r\n";
}

std::string IrcMessageBuilder::buildNeedMoreParamsError(const std::string& serverName, const std::string& command)
{
    std::ostringstream oss;
    oss << ":" << serverName << ERR_NEEDMOREPARAMS << " " << command << " :Not enough parameters";
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildWelcomeMessage(const std::string& serverName, const std::string& nickname, const std::string& realName, const std::string& host)
{
    std::ostringstream oss;
    std::string hostname = host.empty() ? "127.0.0.1" : host;
    oss << ":" << serverName << RPL_WELCOME << nickname
        << " :Welcome to the Internet Relay Network "
        << nickname << "!" << realName << "@" << hostname;
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildNoSuchChannelError(const std::string& serverName, const std::string& channelName) 
{
    std::ostringstream oss;
    oss << ":" << serverName << ERR_NOSUCHCHANNEL << channelName << " :No such channel";
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildChannelOperatorNeededError(const std::string& serverName, const std::string& nickname, const std::string& channelName) 
{
    std::ostringstream oss;
    oss << ":" << serverName << ERR_CHANOPRIVSNEEDED << nickname << " " << channelName << " :You're not channel operator";
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildUserNotInChannelError(const std::string& serverName, const std::string& nickname, const std::string& channelName) 
{
    std::ostringstream oss;
    oss << ":" << serverName << ERR_USERNOTINCHANNEL << nickname << " " << channelName << " :They aren't on that channel";
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildUnknownModeError(const std::string& serverName, const std::string& nickname, char modeChar) 
{
    std::ostringstream oss;
    oss << ":" << serverName << ERR_UNKNOWNMODE << nickname << " " << modeChar << " :is unknown mode char to me";
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildModeChangeMessage(const std::string& nickname, const std::string& username, const std::string& hostname, const std::string& channelName, const std::string& modeString)
{
    std::ostringstream oss;
    oss << ":" << nickname << "!" << username << "@" << hostname << " MODE " << channelName << " " << modeString;
    return oss.str();
}

std::string IrcMessageBuilder::buildNotOnChannelError(const std::string& serverName, const std::string& channelName) 
{
    std::ostringstream oss;
    oss << ":" << serverName << ERR_NOTONCHANNEL << channelName << " :You're not on that channel";
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildNoSuchNickError(const std::string& serverName, const std::string& targetNick) 
{
    std::ostringstream oss;
    oss << ":" << serverName << ERR_NOSUCHNICK << targetNick << " :No such nick/channel";
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildUserOnChannelError(const std::string& serverName, const std::string& targetNick, const std::string& channelName) 
{
    std::ostringstream oss;
    oss << ":" << serverName << ERR_USERONCHANNEL << targetNick << " " << channelName << " :is already on channel";
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildInviteMessage(const std::string& nickname, const std::string& username, const std::string& hostname, const std::string& targetNick, const std::string& channelName)
{
    std::ostringstream oss;
    oss << ":" << nickname << "!" << username << "@" << hostname << " INVITE " << targetNick << " :" << channelName;
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildInvitingReply(const std::string& serverName, const std::string& nickname, const std::string& targetNick, const std::string& channelName) 
{
    std::ostringstream oss;
    oss << ":" << serverName << RPL_INVITING << nickname << " " << targetNick << " :" << channelName;
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildTopicReply(const std::string& serverName, const std::string& nickname, const std::string& channelName, const std::string& topic) 
{
    std::ostringstream oss;
    oss << ":" << serverName << RPL_TOPIC << nickname << " " << channelName << " :" << topic;
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildNoTopicReply(const std::string& serverName, const std::string& nickname, const std::string& channelName) 
{
    std::ostringstream oss;
    oss << ":" << serverName << RPL_NOTOPIC << nickname << " " << channelName << " :No topic is set";
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildTopicMessage(const std::string& nickname, const std::string& username, const std::string& hostname, const std::string& channelName, const std::string& topic)
{
    std::ostringstream oss;
    oss << ":" << nickname << "!" << username << "@" << hostname << " TOPIC " << channelName << " :" << topic;
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildKickMessage(const std::string& nickname, const std::string& username, const std::string& hostname, const std::string& channelName, const std::string& targetNick, const std::string& comment)
{
    std::ostringstream oss;
    oss << ":" << nickname << "!" << username << "@" << hostname << " KICK " << channelName << " " << targetNick << " :" << comment;
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildCapabilityListMessage(const std::string& serverName, const std::string& nick, const std::string& capabilities) 
{
    std::ostringstream oss;
    oss << ":" << serverName << " CAP " << nick << " LS :" << capabilities;
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildInvalidCapSubcommandError(const std::string& serverName, const std::string& nick, const std::string& subCommand) 
{
    std::ostringstream oss;
    oss << ":" << serverName << ERR_INVALIDCAPCMD << nick << " " << subCommand << " :Invalid CAP subcommand";
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildNotRegisteredError(const std::string& serverName) 
{
    std::ostringstream oss;
    oss << ":" << serverName << ERR_NOTREGISTERED << ":You have not registered";
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildUnknownCommandError(const std::string& serverName, const std::string& command) 
{
    std::ostringstream oss;
    oss << ":" << serverName << ERR_UNKNOWNCOMMAND << command << " :Unknown command";
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildAlreadyRegisteredError(const std::string& serverName) 
{
    std::ostringstream oss;
    oss << ":" << serverName << ERR_ALREADYREGISTRED << ":You may not reregister";
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildPasswordMismatchError(const std::string& serverName) 
{
    std::ostringstream oss;
    oss << ":" << serverName << ERR_PASSWDMISMATCH << ":Password incorrect";
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildNoNicknameGivenError(const std::string& serverName) 
{
    std::ostringstream oss;
    oss << ":" << serverName << ERR_NONICKNAMEGIVEN << ":No nickname given";
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildErroneousNicknameError(const std::string& serverName, const std::string& newNickname) 
{
    std::ostringstream oss;
    oss << ":" << serverName << ERR_ERRONEUSNICKNAME << newNickname << " :Erroneous nickname";
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildNicknameInUseError(const std::string& serverName, const std::string& newNickname) 
{
    std::ostringstream oss;
    oss << ":" << serverName << ERR_NICKNAMEINUSE << newNickname << " :Nickname is already in use";
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildNickChangeMessage(const std::string& currentNickname, const std::string& username, const std::string& hostname, const std::string& newNickname)
{
    std::ostringstream oss;
    oss << ":" << currentNickname << "!" << username << "@" << hostname << " NICK :" << newNickname;
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildErroneousUsernameError(const std::string& serverName, const std::string& username) 
{
    std::ostringstream oss;
    oss << ":" << serverName << ERR_ERRONEUSUSERNAME << username << " :Erroneous username";
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildYourHostMessage(const std::string& serverName, const std::string& nick, const std::string& serverVersion) 
{
    std::ostringstream oss;
    oss << ":" << serverName << RPL_YOURHOST << nick 
        << " :Your host is " << serverName << ", running version " << serverVersion;
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildServerCreatedMessage(const std::string& serverName, const std::string& nick, const std::string& creationDate) 
{
    std::ostringstream oss;
    oss << ":" << serverName << RPL_CREATED << nick 
        << " :This server was created " << creationDate;
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildMyInfoMessage(const std::string& serverName, const std::string& nick, const std::string& version, const std::string& userModes, const std::string& channelModes) 
{
    std::ostringstream oss;
    oss << ":" << serverName << RPL_MYINFO << nick << " " << serverName << " " << version 
        << " " << userModes << " " << channelModes;
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildMotdStartMessage(const std::string& serverName, const std::string& nick) 
{
    std::ostringstream oss;
    oss << ":" << serverName << RPL_MOTDSTART << nick << " :- " << serverName << " Message of the Day -";
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildMotdMessage(const std::string& serverName, const std::string& nick, const std::string& message) 
{
    std::ostringstream oss;
    oss << ":" << serverName << RPL_MOTD << nick << " :- " << message;
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildMotdEndMessage(const std::string& serverName, const std::string& nick) 
{
    std::ostringstream oss;
    oss << ":" << serverName << RPL_ENDOFMOTD << nick << " :End of /MOTD command.";
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildNamesReply(const std::string& serverName, const std::string& nick, const std::string& channelName, const std::string& nickList) 
{
    std::ostringstream oss;
    oss << ":" << serverName << RPL_NAMREPLY << nick << " = " << channelName << " :" << nickList;
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildEndOfNamesMessage(const std::string& serverName, const std::string& nick, const std::string& channelName) 
{
    std::ostringstream oss;
    oss << ":" << serverName << RPL_ENDOFNAMES << nick << " " << channelName << " :End of /NAMES list.";
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildBadChannelMaskError(const std::string& serverName, const std::string& channelName) 
{
    std::ostringstream oss;
    oss << ":" << serverName << ERR_BADCHANMASK << channelName << " :Bad Channel Mask";
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildInviteOnlyChannelError(const std::string& serverName, const std::string& channelName) 
{
    std::ostringstream oss;
    oss << ":" << serverName << ERR_INVITEONLYCHAN << channelName << " :Cannot join channel (+i)";
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildBadChannelKeyError(const std::string& serverName, const std::string& channelName) 
{
    std::ostringstream oss;
    oss << ":" << serverName << ERR_BADCHANNELKEY << channelName << " :Cannot join channel (+k)";
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildChannelIsFullError(const std::string& serverName, const std::string& channelName) 
{
    std::ostringstream oss;
    oss << ":" << serverName << ERR_CHANNELISFULL << channelName << " :Cannot join channel (+l)";
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildJoinMessage(const std::string& nickname, const std::string& username, const std::string& serverIp, const std::string& channelName)
{
    std::ostringstream oss;
    std::string host = serverIp.empty() ? "127.0.0.1" : serverIp;
    oss << ":" << nickname << "!" << username << "@" << host << " JOIN :" << channelName;
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildPartMessage(const std::string& nickname, const std::string& username, const std::string& serverIp, const std::string& channelName)
{
    std::ostringstream oss;
    std::string host = serverIp.empty() ? "127.0.0.1" : serverIp;
    oss << ":" << nickname << "!" << username << "@" << host << " PART " << channelName;
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildQuitMessage(const std::string& nickname, const std::string& username, const std::string& serverIp, const std::string& reason)
{
    std::ostringstream oss;
    std::string host = serverIp.empty() ? "127.0.0.1" : serverIp;
    oss << ":" << nickname << "!" << username << "@" << host << " QUIT :" << reason;
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildDisconnectMessage(const std::string& reason) 
{
    std::ostringstream oss;
    oss << "ERROR :" << reason;
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildCannotSendToChannelError(const std::string& serverName, const std::string& nickname, const std::string& target) 
{
    std::ostringstream oss;
    oss << ":" << serverName << ERR_CANNOTSENDTOCHAN << nickname << " " << target << " :Cannot send to channel";
    return truncateAndAppend(oss.str());
}

std::string IrcMessageBuilder::buildChannelModeIsResponse(
    const std::string& serverName,
    const std::string& nickname,
    const std::string& channelName,
    const std::string& modes,
    const std::string& modeParams
)
{
    std::ostringstream oss;
    oss << ":" << serverName << RPL_CHANNELMODEIS << nickname << " " << channelName << " " << modes;
    if (!modeParams.empty()) {
        oss << " " << modeParams;
    }
    return truncateAndAppend(oss.str());
}