#ifndef IRC_CODES_HPP
#define IRC_CODES_HPP

#include <string>

               /* PARTIE ERROR CODES */

// 001 RPL_WELCOME - Message de bienvenue après connexion réussie
const std::string RPL_WELCOME = " 001 ";
const std::string RPL_WELCOME_MSG = " :Welcome to the Internet Relay Network nickname!realName@host\r\n";

// 002 RPL_YOURHOST - Informations sur le serveur hôte
const std::string RPL_YOURHOST = " 002 ";
const std::string RPL_YOURHOST_MSG = " :Your host is serverName, running version serverVersion\r\n";

// 003 RPL_CREATED - Date de création du serveur
const std::string RPL_CREATED = " 003 ";
const std::string RPL_CREATED_MSG = " :This server was created at some point in the past\r\n";

// 004 RPL_MYINFO - Informations du serveur (version, modes supportés)
const std::string RPL_MYINFO = " 004 ";
const std::string RPL_MYINFO_MSG = " serverName 1.0 o o\r\n";

// 401 ERR_NOSUCHNICK - Pseudonyme ou canal inexistant
const std::string ERR_NOSUCHNICK = " 401 ";
const std::string ERR_NOSUCHNICK_MSG = " <nickname> :No such nick/channel\r\n";

// 402 ERR_NOSUCHSERVER - Serveur inexistant
const std::string ERR_NOSUCHSERVER = " 402 ";
const std::string ERR_NOSUCHSERVER_MSG = " <server> :No such server\r\n";

// 403 ERR_NOSUCHCHANNEL - Le canal spécifié n'existe pas
const std::string ERR_NOSUCHCHANNEL = " 403 ";
const std::string ERR_NOSUCHCHANNEL_MSG = " channelName :No such channel\r\n";

// 404 ERR_CANNOTSENDTOCHAN - Impossible d'envoyer un message sur ce canal
const std::string ERR_CANNOTSENDTOCHAN = " 404 ";
const std::string ERR_CANNOTSENDTOCHAN_MSG = " <channel> :Cannot send to channel\r\n";

// 405 ERR_TOOMANYCHANNELS - Trop de canaux rejoints
const std::string ERR_TOOMANYCHANNELS = " 405 ";
const std::string ERR_TOOMANYCHANNELS_MSG = " <channel> :You have joined too many channels\r\n";

// 406 ERR_WASNOSUCHNICK - Ce pseudonyme n'existait pas
const std::string ERR_WASNOSUCHNICK = " 406 ";
const std::string ERR_WASNOSUCHNICK_MSG = " <nickname> :There was no such nickname\r\n";

// 407 ERR_TOOMANYTARGETS - Trop de destinataires, message non délivré
const std::string ERR_TOOMANYTARGETS = " 407 ";
const std::string ERR_TOOMANYTARGETS_MSG = " <target> :Duplicate recipients. No message delivered\r\n";

// 409 ERR_NOORIGIN - Aucune origine spécifiée
const std::string ERR_NOORIGIN = " 409 ";
const std::string ERR_NOORIGIN_MSG = " :No origin specified\r\n";

// 410 ERR_INVALIDCAPCMD - Sous-commande CAP invalide
const std::string ERR_INVALIDCAPCMD = " 410 ";
const std::string ERR_INVALIDCAPCMD_MSG = " :Invalid CAP subcommand\r\n";

// 411 ERR_NORECIPIENT - Aucun destinataire fourni
const std::string ERR_NORECIPIENT = " 411 ";
const std::string ERR_NORECIPIENT_MSG = " :No recipient given (<command>)\r\n";

// 412 ERR_NOTEXTTOSEND - Aucun texte à envoyer
const std::string ERR_NOTEXTTOSEND = " 412 ";
const std::string ERR_NOTEXTTOSEND_MSG = " :No text to send\r\n";

// 413 ERR_NOTOPLEVEL - Aucun domaine de premier niveau spécifié
const std::string ERR_NOTOPLEVEL = " 413 ";
const std::string ERR_NOTOPLEVEL_MSG = " <mask> :No toplevel domain specified\r\n";

// 414 ERR_WILDTOPLEVEL - Caractère générique dans le domaine de premier niveau
const std::string ERR_WILDTOPLEVEL = " 414 ";
const std::string ERR_WILDTOPLEVEL_MSG = " <mask> :Wildcard in toplevel domain\r\n";

// 421 ERR_UNKNOWNCOMMAND - Commande inconnue
const std::string ERR_UNKNOWNCOMMAND = " 421 ";
const std::string ERR_UNKNOWNCOMMAND_MSG = " <command> :Unknown command\r\n";

// 422 ERR_NOMOTD - Fichier MOTD manquant
const std::string ERR_NOMOTD = " 422 ";
const std::string ERR_NOMOTD_MSG = " :MOTD File is missing\r\n";

// 423 ERR_NOADMININFO - Aucune information administrative disponible
const std::string ERR_NOADMININFO = " 423 ";
const std::string ERR_NOADMININFO_MSG = " <server> :No administrative info available\r\n";

// 424 ERR_FILEERROR - Erreur de fichier lors de l'opération
const std::string ERR_FILEERROR = " 424 ";
const std::string ERR_FILEERROR_MSG = " :File error doing <operation> on <file>\r\n";

// 431 ERR_NONICKNAMEGIVEN - Aucun pseudonyme fourni
const std::string ERR_NONICKNAMEGIVEN = " 431 ";
const std::string ERR_NONICKNAMEGIVEN_MSG = " :No nickname given\r\n";

// 432 ERR_ERRONEUSNICKNAME - Pseudonyme invalide ou mal formé
const std::string ERR_ERRONEUSNICKNAME = " 432 ";
const std::string ERR_ERRONEUSNICKNAME_MSG = " <nickname> :Erroneous nickname\r\n";

// 491 ERR_ERRONEUSUSERNAME - Nom d'utilisateur invalide ou mal formé
const std::string ERR_ERRONEUSUSERNAME = " 491 ";
const std::string ERR_ERRONEUSUSERNAME_MSG = " <username> :Erroneous username\r\n";

// 433 ERR_NICKNAMEINUSE - Pseudonyme déjà utilisé
const std::string ERR_NICKNAMEINUSE = " 433 ";
const std::string ERR_NICKNAMEINUSE_MSG = " <nickname> :Nickname is already in use\r\n";

// 436 ERR_NICKCOLLISION - Collision de pseudonymes
const std::string ERR_NICKCOLLISION = " 436 ";
const std::string ERR_NICKCOLLISION_MSG = " <nickname> :Nickname collision KILL\r\n";

// 441 ERR_USERNOTINCHANNEL - L'utilisateur n'est pas sur ce canal
const std::string ERR_USERNOTINCHANNEL = " 441 ";
const std::string ERR_USERNOTINCHANNEL_MSG = " <user> <channel> :They aren't on that channel\r\n";

// 442 ERR_NOTONCHANNEL - Vous n'êtes pas sur ce canal
const std::string ERR_NOTONCHANNEL = " 442 ";
const std::string ERR_NOTONCHANNEL_MSG = " <channel> :You're not on that channel\r\n";

// 443 ERR_USERONCHANNEL - L'utilisateur est déjà sur le canal
const std::string ERR_USERONCHANNEL = " 443 ";
const std::string ERR_USERONCHANNEL_MSG = " <user> <channel> :is already on channel\r\n";

// 444 ERR_NOLOGIN - Utilisateur non connecté
const std::string ERR_NOLOGIN = " 444 ";
const std::string ERR_NOLOGIN_MSG = " <user> :User not logged in\r\n";

// 445 ERR_SUMMONDISABLED - Commande SUMMON désactivée
const std::string ERR_SUMMONDISABLED = " 445 ";
const std::string ERR_SUMMONDISABLED_MSG = " :SUMMON has been disabled\r\n";

// 446 ERR_USERSDISABLED - Commande USERS désactivée
const std::string ERR_USERSDISABLED = " 446 ";
const std::string ERR_USERSDISABLED_MSG = " :USERS has been disabled\r\n";

// 451 ERR_NOTREGISTERED - Enregistrement requis avant cette commande
const std::string ERR_NOTREGISTERED = " 451 ";
const std::string ERR_NOTREGISTERED_MSG = " :You have not registered\r\n";

// 461 ERR_NEEDMOREPARAMS - Paramètres insuffisants pour la commande
const std::string ERR_NEEDMOREPARAMS = " 461 ";
const std::string ERR_NEEDMOREPARAMS_MSG = " <command> :Not enough parameters\r\n";

// 462 ERR_ALREADYREGISTRED - Déjà enregistré, impossible de se réenregistrer
const std::string ERR_ALREADYREGISTRED = " 462 ";
const std::string ERR_ALREADYREGISTRED_MSG = " :You may not reregister\r\n";

// 463 ERR_NOPERMFORHOST - Hôte non privilégié
const std::string ERR_NOPERMFORHOST = " 463 ";
const std::string ERR_NOPERMFORHOST_MSG = " :Your host isn't among the privileged\r\n";

// 464 ERR_PASSWDMISMATCH - Mot de passe incorrect
const std::string ERR_PASSWDMISMATCH = " 464 ";
const std::string ERR_PASSWDMISMATCH_MSG = " :Password incorrect\r\n";

// 465 ERR_YOUREBANNEDCREEP - Vous êtes banni de ce serveur
const std::string ERR_YOUREBANNEDCREEP = " 465 ";
const std::string ERR_YOUREBANNEDCREEP_MSG = " :You are banned from this server\r\n";

// 466 ERR_YOUWILLBEBANNED - Vous serez banni
const std::string ERR_YOUWILLBEBANNED = " 466 ";
const std::string ERR_YOUWILLBEBANNED_MSG = " :You will be banned\r\n";

// 467 ERR_KEYSET - Clé de canal déjà définie
const std::string ERR_KEYSET = " 467 ";
const std::string ERR_KEYSET_MSG = " <channel> :Channel key already set\r\n";

// 471 ERR_CHANNELISFULL - Canal plein, limite d'utilisateurs atteinte
const std::string ERR_CHANNELISFULL = " 471 ";
const std::string ERR_CHANNELISFULL_MSG = " <channel> :Cannot join channel (+l)\r\n";

// 472 ERR_UNKNOWNMODE - Flag de mode inconnu
const std::string ERR_UNKNOWNMODE = " 472 ";
const std::string ERR_UNKNOWNMODE_MSG = " <character> :is unknown mode char to me\r\n";

// 473 ERR_INVITEONLYCHAN - Canal sur invitation uniquement
const std::string ERR_INVITEONLYCHAN = " 473 ";
const std::string ERR_INVITEONLYCHAN_MSG = " <channel> :Cannot join channel (+i)\r\n";

// 474 ERR_BANNEDFROMCHAN - Banni de ce canal
const std::string ERR_BANNEDFROMCHAN = " 474 ";
const std::string ERR_BANNEDFROMCHAN_MSG = " <channel> :Cannot join channel (+b)\r\n";

// 475 ERR_BADCHANNELKEY - Clé de canal incorrecte
const std::string ERR_BADCHANNELKEY = " 475 ";
const std::string ERR_BADCHANNELKEY_MSG = " <channel> :Cannot join channel (+k)\r\n";

// 476 ERR_BADCHANMASK - Masque de canal invalide
const std::string ERR_BADCHANMASK = " 476 ";
const std::string ERR_BADCHANMASK_MSG = " <channel> :Bad channel mask\r\n";

// 481 ERR_NOPRIVILEGES - Permission refusée, vous n'êtes pas opérateur IRC
const std::string ERR_NOPRIVILEGES = " 481 ";
const std::string ERR_NOPRIVILEGES_MSG = " :Permission Denied- You're not an IRC operator\r\n";

// 482 ERR_CHANOPRIVSNEEDED - Privilèges d'opérateur requis pour cette action
const std::string ERR_CHANOPRIVSNEEDED = " 482 ";
const std::string ERR_CHANOPRIVSNEEDED_MSG = " <channel> :You're not channel operator\r\n";

// 483 ERR_CANTKILLSERVER - Impossible de tuer un serveur
const std::string ERR_CANTKILLSERVER = " 483 ";
const std::string ERR_CANTKILLSERVER_MSG = " :You can't kill a server!\r\n";

// 491 ERR_NOOPERHOST - Aucune ligne O pour votre hôte
const std::string ERR_NOOPERHOST = " 491 ";
const std::string ERR_NOOPERHOST_MSG = " :No O-lines for your host\r\n";

// 501 ERR_UMODEUNKNOWNFLAG - Flag de mode utilisateur inconnu
const std::string ERR_UMODEUNKNOWNFLAG = "501 ";
const std::string ERR_UMODEUNKNOWNFLAG_MSG = " :Unknown MODE flag\r\n";

// 502 ERR_USERSDONTMATCH - Impossible de changer le mode d'autres utilisateurs
const std::string ERR_USERSDONTMATCH = "502 ";
const std::string ERR_USERSDONTMATCH_MSG = " :Can't change mode for other users\r\n";


               /* PARTIE REPLY CODES */

// 300 RPL_NONE - Aucun texte
const std::string RPL_NONE = " 300 ";
const std::string RPL_NONE_MSG = " :No text\r\n";

// 302 RPL_USERHOST - Informations d'hôte utilisateur
const std::string RPL_USERHOST = " 302 ";
const std::string RPL_USERHOST_MSG = " :[<reply>{<space><reply>}]\r\n";

// 303 RPL_ISON - Liste des utilisateurs en ligne
const std::string RPL_ISON = " 303 ";
const std::string RPL_ISON_MSG = " :[<nick> {<space><nick>}]\r\n";

// 301 RPL_AWAY - Message d'absence de l'utilisateur
const std::string RPL_AWAY = " 301 ";
const std::string RPL_AWAY_MSG = " <nick> :<away message>\r\n";

// 305 RPL_UNAWAY - Plus marqué comme absent
const std::string RPL_UNAWAY = " 305 ";
const std::string RPL_UNAWAY_MSG = " :You are no longer marked as being away\r\n";

// 306 RPL_NOWAWAY - Marqué comme absent
const std::string RPL_NOWAWAY = " 306 ";
const std::string RPL_NOWAWAY_MSG = " :You have been marked as being away\r\n";

// 311 RPL_WHOISUSER - Informations utilisateur WHOIS
const std::string RPL_WHOISUSER = " 311 ";
const std::string RPL_WHOISUSER_MSG = " <nick> <user> <host> * :<real name>\r\n";

// 312 RPL_WHOISSERVER - Informations serveur WHOIS
const std::string RPL_WHOISSERVER = " 312 ";
const std::string RPL_WHOISSERVER_MSG = " <nick> <server> :<server info>\r\n";

// 313 RPL_WHOISOPERATOR - Utilisateur est opérateur IRC
const std::string RPL_WHOISOPERATOR = " 313 ";
const std::string RPL_WHOISOPERATOR_MSG = " <nick> :is an IRC operator\r\n";

// 317 RPL_WHOISIDLE - Temps d'inactivité de l'utilisateur
const std::string RPL_WHOISIDLE = " 317 ";
const std::string RPL_WHOISIDLE_MSG = " <nick> <integer> :seconds idle\r\n";

// 318 RPL_ENDOFWHOIS - Fin de la liste WHOIS
const std::string RPL_ENDOFWHOIS = " 318 ";
const std::string RPL_ENDOFWHOIS_MSG = " <nick> :End of /WHOIS list\r\n";

// 319 RPL_WHOISCHANNELS - Canaux de l'utilisateur WHOIS
const std::string RPL_WHOISCHANNELS = " 319 ";
const std::string RPL_WHOISCHANNELS_MSG = " <nick> :{[@|+]<channel><space>}\r\n";

// 314 RPL_WHOWASUSER - Informations utilisateur WHOWAS
const std::string RPL_WHOWASUSER = " 314 ";
const std::string RPL_WHOWASUSER_MSG = " <nick> <user> <host> * :<real name>\r\n";

// 369 RPL_ENDOFWHOWAS - Fin de la liste WHOWAS
const std::string RPL_ENDOFWHOWAS = " 369 ";
const std::string RPL_ENDOFWHOWAS_MSG = " <nick> :End of WHOWAS\r\n";

// 321 RPL_LISTSTART - Début de la liste des canaux
const std::string RPL_LISTSTART = " 321 ";
const std::string RPL_LISTSTART_MSG = " Channel :Users Name\r\n";

// 322 RPL_LIST - Entrée de liste de canal
const std::string RPL_LIST = " 322 ";
const std::string RPL_LIST_MSG = " <channel> <# visible> :<topic>\r\n";

// 323 RPL_LISTEND - Fin de la liste des canaux
const std::string RPL_LISTEND = " 323 ";
const std::string RPL_LISTEND_MSG = " :End of /LIST\r\n";

// 324 RPL_CHANNELMODEIS - Mode actuel du canal
const std::string RPL_CHANNELMODEIS = " 324 ";
const std::string RPL_CHANNELMODEIS_MSG = " <channel> <mode> <mode params>\r\n";

// 331 RPL_NOTOPIC - Aucun sujet défini pour ce canal
const std::string RPL_NOTOPIC = " 331 ";
const std::string RPL_NOTOPIC_MSG = " <channel> :No topic is set\r\n";

// 332 RPL_TOPIC - Affichage du sujet du canal
const std::string RPL_TOPIC = " 332 ";
const std::string RPL_TOPIC_MSG = " <channel> :<topic>\r\n";

// 341 RPL_INVITING - Confirmation d'invitation envoyée
const std::string RPL_INVITING = " 341 ";
const std::string RPL_INVITING_MSG = " <channel> <nick>\r\n";

// 342 RPL_SUMMONING - Convocation d'utilisateur vers IRC
const std::string RPL_SUMMONING = " 342 ";
const std::string RPL_SUMMONING_MSG = " <user> :Summoning user to IRC\r\n";

// 351 RPL_VERSION - Version du serveur
const std::string RPL_VERSION = " 351 ";
const std::string RPL_VERSION_MSG = " <version>.<debuglevel> <server> :<comments>\r\n";

// 352 RPL_WHOREPLY - Réponse WHO d'un utilisateur
const std::string RPL_WHOREPLY = " 352 ";
const std::string RPL_WHOREPLY_MSG = " <channel> <user> <host> <server> <nick> <H|G>[*][@|+] :<hopcount> <real name>\r\n";

// 315 RPL_ENDOFWHO - Fin de la liste WHO
const std::string RPL_ENDOFWHO = " 315 ";
const std::string RPL_ENDOFWHO_MSG = " <name> :End of /WHO list\r\n";

// 353 RPL_NAMREPLY - Liste des utilisateurs sur un canal
const std::string RPL_NAMREPLY = " 353 ";
const std::string RPL_NAMREPLY_MSG = " <channel> :[[@|+]<nick> [[@|+]<nick> [...]]]\r\n";

// 366 RPL_ENDOFNAMES - Fin de la liste des noms
const std::string RPL_ENDOFNAMES = " 366 ";
const std::string RPL_ENDOFNAMES_MSG = " <channel> :End of /NAMES list\r\n";

// 364 RPL_LINKS - Information de liaison serveur
const std::string RPL_LINKS = " 364 ";
const std::string RPL_LINKS_MSG = " <mask> <server> :<hopcount> <server info>\r\n";

// 365 RPL_ENDOFLINKS - Fin de la liste des liaisons
const std::string RPL_ENDOFLINKS = " 365 ";
const std::string RPL_ENDOFLINKS_MSG = " <mask> :End of /LINKS list\r\n";

// 367 RPL_BANLIST - Entrée de liste de bannissement
const std::string RPL_BANLIST = " 367 ";
const std::string RPL_BANLIST_MSG = " <channel> <banid>\r\n";

// 368 RPL_ENDOFBANLIST - Fin de la liste de bannissement du canal
const std::string RPL_ENDOFBANLIST = " 368 ";
const std::string RPL_ENDOFBANLIST_MSG = " <channel> :End of channel ban list\r\n";

// 371 RPL_INFO - Information du serveur
const std::string RPL_INFO = " 371 ";
const std::string RPL_INFO_MSG = " :<string>\r\n";

// 374 RPL_ENDOFINFO - Fin de la liste d'informations
const std::string RPL_ENDOFINFO = " 374 ";
const std::string RPL_ENDOFINFO_MSG = " :End of /INFO list\r\n";

// 375 RPL_MOTDSTART - Début du message du jour
const std::string RPL_MOTDSTART = " 375 ";
const std::string RPL_MOTDSTART_MSG = " :- <server> Message of the day -\r\n";

// 372 RPL_MOTD - Ligne du message du jour
const std::string RPL_MOTD = " 372 ";
const std::string RPL_MOTD_MSG = " :- <text>\r\n";

// 376 RPL_ENDOFMOTD - Fin du message du jour
const std::string RPL_ENDOFMOTD = " 376 ";
const std::string RPL_ENDOFMOTD_MSG = " :End of /MOTD command\r\n";

// 381 RPL_YOUREOPER - Vous êtes maintenant opérateur IRC
const std::string RPL_YOUREOPER = " 381 ";
const std::string RPL_YOUREOPER_MSG = " :You are now an IRC operator\r\n";

// 382 RPL_REHASHING - Rechargement de la configuration
const std::string RPL_REHASHING = " 382 ";
const std::string RPL_REHASHING_MSG = " <config file> :Rehashing\r\n";

// 391 RPL_TIME - Heure du serveur
const std::string RPL_TIME = " 391 ";
const std::string RPL_TIME_MSG = " <server> :<time string>\r\n";

// 392 RPL_USERSSTART - Début de la liste des utilisateurs
const std::string RPL_USERSSTART = " 392 ";
const std::string RPL_USERSSTART_MSG = " :UserID Terminal Host\r\n";

// 393 RPL_USERS - Entrée de liste d'utilisateur
const std::string RPL_USERS = " 393 ";
const std::string RPL_USERS_MSG = " :%-8s %-9s %-8s\r\n";

// 394 RPL_ENDOFUSERS - Fin de la liste des utilisateurs
const std::string RPL_ENDOFUSERS = " 394 ";
const std::string RPL_ENDOFUSERS_MSG = " :End of users\r\n";

// 395 RPL_NOUSERS - Aucun utilisateur connecté
const std::string RPL_NOUSERS = " 395 ";
const std::string RPL_NOUSERS_MSG = " :Nobody logged in\r\n";


#endif