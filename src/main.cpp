#include "../inc/Server.hpp"
#include "../inc/Colors.hpp"


int main(int argc, char **argv)
{
    if (argc != 3)
    {
        std::cerr << "Usage: ./ircserv <port> <password>" << std::endl;
        return EXIT_FAILURE;
    }

    char *endptr;
    long port = std::strtol(argv[1], &endptr, 10);

    if (*endptr != '\0' || port <= 0 || port > MAX_UINT16_BITS)
    {
        std::cerr << "Port invalide. Veuillez spécifier un port entre 1 et 65535." << std::endl;
        return EXIT_FAILURE;
    }

    std::string password(argv[2]);

    try 
    {
        std::cout << GREEN;
        std::cout << "\nServer started successfully!\n";
        std::cout << BLUE;
        std::cout << "------------------------------------------------------------------------------------\n";
        std::cout << YELLOW;
        std::cout << "Port     : " << WHITE << port << "\n";
        std::cout << YELLOW << "Password : " << WHITE << password << "\n";
        std::cout << BLUE;
        std::cout << "====================================================================================\n";
        std::cout << NC;
        Server server(static_cast<unsigned short>(port), password);
        server.run();
    }
    catch (const std::exception &e)
    {
        std::cerr << "Erreur du serveur : " << e.what() << std::endl;
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}