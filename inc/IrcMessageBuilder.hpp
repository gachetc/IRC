#ifndef IRCMESSAGEBUILDER_HPP
#define IRCMESSAGEBUILDER_HPP

#include "IrcNumericReplies.hpp"

#include <string>
#include <sstream>

class IrcMessageBuilder
{
    public:

        static std::string truncateAndAppend(const std::string& message);

        // 461 ERR_NEEDMOREPARAMS - Paramètres insuffisants pour la commande
        static std::string buildNeedMoreParamsError(const std::string& serverName, const std::string& command);

        // 001 RPL_WELCOME - Message de bienvenue après connexion réussie
        static std::string buildWelcomeMessage(const std::string& serverName, const std::string& nickname, const std::string& realName, const std::string& host);

        // 403 ERR_NOSUCHCHANNEL - Le canal spécifié n'existe pas
        static std::string buildNoSuchChannelError(const std::string& serverName, const std::string& channelName);

        // 482 ERR_CHANOPRIVSNEEDED - Privilèges d'opérateur requis pour cette action
        static std::string buildChannelOperatorNeededError(const std::string& serverName, const std::string& nickname, const std::string& channelName);

        // 441 ERR_USERNOTINCHANNEL - L'utilisateur n'est pas sur ce canal
        static std::string buildUserNotInChannelError(const std::string& serverName, const std::string& nickname, const std::string& channelName);

        // 472 ERR_UNKNOWNMODE - Flag de mode inconnu
        static std::string buildUnknownModeError(const std::string& serverName, const std::string& nickname, char modeChar);

        // MSG_MODE - Message de changement de mode sur un canal
        static std::string buildModeChangeMessage(const std::string& nickname, const std::string& username, const std::string& hostname, const std::string& channelName, const std::string& modeString);

        // 442 ERR_NOTONCHANNEL - Vous n'êtes pas sur ce canal
        static std::string buildNotOnChannelError(const std::string& serverName, const std::string& channelName);

        // 401 ERR_NOSUCHNICK - Pseudonyme ou canal inexistant
        static std::string buildNoSuchNickError(const std::string& serverName, const std::string& targetNick);

        // 443 ERR_USERONCHANNEL - L'utilisateur est déjà sur le canal
        static std::string buildUserOnChannelError(const std::string& serverName, const std::string& targetNick, const std::string& channelName);

        // MSG_INVITE - Message d'invitation d'un utilisateur sur un canal
        static std::string buildInviteMessage(const std::string& nickname, const std::string& username, const std::string& hostname, const std::string& targetNick, const std::string& channelName);

        // 341 RPL_INVITING - Confirmation d'invitation envoyée
        static std::string buildInvitingReply(const std::string& serverName, const std::string& nickname, const std::string& targetNick, const std::string& channelName);

        // 332 RPL_TOPIC - Affichage du sujet du canal
        static std::string buildTopicReply(const std::string& serverName, const std::string& nickname, const std::string& channelName, const std::string& topic);

        // 331 RPL_NOTOPIC - Aucun sujet défini pour ce canal
        static std::string buildNoTopicReply(const std::string& serverName, const std::string& nickname, const std::string& channelName);

        // MSG_TOPIC - Message de changement de sujet du canal
        static std::string buildTopicMessage(const std::string& nickname, const std::string& username, const std::string& hostname, const std::string& channelName, const std::string& topic);

        // MSG_KICK - Message d'exclusion d'un utilisateur du canal
        static std::string buildKickMessage(const std::string& nickname, const std::string& username, const std::string& hostname, const std::string& channelName, const std::string& targetNick, const std::string& comment);

        // MSG_CAP - Liste des capacités supportées par le serveur
        static std::string buildCapabilityListMessage(const std::string& serverName, const std::string& nick, const std::string& capabilities);

        // 410 ERR_INVALIDCAPCMD - Sous-commande CAP invalide
        static std::string buildInvalidCapSubcommandError(const std::string& serverName, const std::string& nick, const std::string& subCommand);

        // 451 ERR_NOTREGISTERED - Enregistrement requis avant cette commande
        static std::string buildNotRegisteredError(const std::string& serverName);

        // 421 ERR_UNKNOWNCOMMAND - Commande inconnue
        static std::string buildUnknownCommandError(const std::string& serverName, const std::string& command);

        // 462 ERR_ALREADYREGISTRED - Déjà enregistré, impossible de se réenregistrer
        static std::string buildAlreadyRegisteredError(const std::string& serverName);

        // 464 ERR_PASSWDMISMATCH - Mot de passe incorrect
        static std::string buildPasswordMismatchError(const std::string& serverName);

        // 431 ERR_NONICKNAMEGIVEN - Aucun pseudonyme fourni
        static std::string buildNoNicknameGivenError(const std::string& serverName);

        // 432 ERR_ERRONEUSNICKNAME - Pseudonyme invalide ou mal formé
        static std::string buildErroneousNicknameError(const std::string& serverName, const std::string& newNickname);

        // 433 ERR_NICKNAMEINUSE - Pseudonyme déjà utilisé
        static std::string buildNicknameInUseError(const std::string& serverName, const std::string& newNickname);

        // MSG_NICK - Message de changement de pseudonyme
        static std::string buildNickChangeMessage(const std::string& currentNickname, const std::string& username, const std::string& hostname, const std::string& newNickname);

        // 491 ERR_ERRONEUSUSERNAME - Nom d'utilisateur invalide ou mal formé
        static std::string buildErroneousUsernameError(const std::string& serverName, const std::string& username);

        // 002 RPL_YOURHOST - Informations sur le serveur hôte
        static std::string buildYourHostMessage(const std::string& serverName, const std::string& nick, const std::string& serverVersion);

        // 003 RPL_CREATED - Date de création du serveur
        static std::string buildServerCreatedMessage(const std::string& serverName, const std::string& nick, const std::string& creationDate);

        // 004 RPL_MYINFO - Informations du serveur (version, modes supportés)
        static std::string buildMyInfoMessage(const std::string& serverName, const std::string& nick, const std::string& version, const std::string& userModes, const std::string& channelModes);

        // 375 RPL_MOTDSTART - Début du message du jour
        static std::string buildMotdStartMessage(const std::string& serverName, const std::string& nick);

        // 372 RPL_MOTD - Ligne du message du jour
        static std::string buildMotdMessage(const std::string& serverName, const std::string& nick, const std::string& message);

        // 376 RPL_ENDOFMOTD - Fin du message du jour
        static std::string buildMotdEndMessage(const std::string& serverName, const std::string& nick);

        // 353 RPL_NAMREPLY - Liste des utilisateurs sur un canal
        static std::string buildNamesReply(const std::string& serverName, const std::string& nick, const std::string& channelName, const std::string& nickList);

        // 366 RPL_ENDOFNAMES - Fin de la liste des noms
        static std::string buildEndOfNamesMessage(const std::string& serverName, const std::string& nick, const std::string& channelName);

        // 476 ERR_BADCHANMASK - Masque de canal invalide
        static std::string buildBadChannelMaskError(const std::string& serverName, const std::string& channelName);

        // 473 ERR_INVITEONLYCHAN - Canal sur invitation uniquement
        static std::string buildInviteOnlyChannelError(const std::string& serverName, const std::string& channelName);

        // 475 ERR_BADCHANNELKEY - Clé de canal incorrecte
        static std::string buildBadChannelKeyError(const std::string& serverName, const std::string& channelName);

        // 471 ERR_CHANNELISFULL - Canal plein, limite d'utilisateurs atteinte
        static std::string buildChannelIsFullError(const std::string& serverName, const std::string& channelName);

        // MSG_JOIN - Message de connexion à un canal
        static std::string buildJoinMessage(const std::string& nickname, const std::string& username, const std::string& serverIp, const std::string& channelName);

        // MSG_PART - Message de départ d'un canal
        static std::string buildPartMessage(const std::string& nickname, const std::string& username, const std::string& serverIp, const std::string& channelName);
        
        static std::string buildQuitMessage(const std::string& nickname, const std::string& username, const std::string& serverIp, const std::string& reason);
        
        // MSG_ERROR - Message d'erreur pour déconnexion propre
        static std::string buildDisconnectMessage(const std::string& reason);

        // 404 ERR_CANNOTSENDTOCHAN - Impossible d'envoyer un message sur ce canal
        static std::string buildCannotSendToChannelError(const std::string& serverName, const std::string& nickname, const std::string& target);

        static std::string buildChannelModeIsResponse(const std::string& serverName, const std::string& nickname, const std::string& channelName, const std::string& modes, const std::string& modeParams);
};

#endif
