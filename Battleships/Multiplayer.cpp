#include "Multiplayer.h"
#include "Player.h"

SOCKET server_socket, client_socket;

// Function to start the server (Player 1 acts as the server)
int startServer() {
    WSADATA wsa;
    struct sockaddr_in server, client;

    // Initialize Winsock
    std::cout << "Initializing Winsock..." << std::endl;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        std::cerr << "Failed to initialize. Error Code: " << WSAGetLastError() << std::endl;
        return 1;
    }

    // Create a socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == INVALID_SOCKET) {
        std::cerr << "Could not create socket. Error Code: " << WSAGetLastError() << std::endl;
        return 1;
    }

    // Prepare the sockaddr_in structure
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8888);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr*)&server, sizeof(server)) == SOCKET_ERROR) {
        std::cerr << "Bind failed. Error Code: " << WSAGetLastError() << std::endl;
        return 1;
    }

    // Listen for incoming connections
    listen(server_socket, 1); // We only need one connection (Player 2)

    std::cout << "Waiting for Player 2 to connect..." << std::endl;

    // Accept the incoming connection from Player 2
    int client_size = sizeof(struct sockaddr_in);
    client_socket = accept(server_socket, (struct sockaddr*)&client, &client_size);
    if (client_socket == INVALID_SOCKET) {
        std::cerr << "Accept failed. Error Code: " << WSAGetLastError() << std::endl;
        return 1;
    }

    std::cout << "Player 2 connected!" << std::endl;

    return 0;
}

// Function to connect to the server (Player 2 connects to Player 1)
int connectServer(const char* ip = "127.0.0.1")
{
    WSADATA wsa;
    struct sockaddr_in server;

    // Initialize Winsock
    std::cout << "Initializing Winsock..." << std::endl;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        std::cerr << "Failed to initialize. Error Code: " << WSAGetLastError() << std::endl;
        return 1;
    }

    // Create a socket
    if ((client_socket = socket(AF_INET, SOCK_STREAM, 0)) == INVALID_SOCKET) {
        std::cerr << "Could not create socket. Error Code: " << WSAGetLastError() << std::endl;
        return 1;
    }

    // Specify the server address and port
    server.sin_addr.s_addr = inet_addr(ip);  // Server's IP address
    server.sin_family = AF_INET;
    server.sin_port = htons(8888);

    // Connect to the server
    if (connect(client_socket, (struct sockaddr*)&server, sizeof(server)) < 0) {
        std::cerr << "Connection failed. Error Code: " << WSAGetLastError() << std::endl;
        return 1;
    }

    std::cout << "Connected to Player 1!" << std::endl;

    return 0;
}
void sendPlayer(const Player& player) {
    // Create a buffer to hold serialized data
    std::vector<char> buffer;

    // Serialize the player object into the buffer
    serializePlayer(player, buffer);

    // Send the serialized data over the socket
    send(client_socket, buffer.data(), buffer.size(), 0);
}

Player receivePlayer() {
    // Assume we know the size of the incoming buffer
    char buffer[2048]; // You may need to adjust this based on actual size

    // Receive data from the socket
    int recv_size = recv(client_socket, buffer, sizeof(buffer), 0);
    if (recv_size == SOCKET_ERROR) {
        std::cerr << "Receive failed. Error: " << WSAGetLastError() << std::endl;
        return Player(); // Return empty player on error
    }

    // Deserialize the data back into a Player object
    Player player = deserializePlayer(buffer, recv_size);
    return player;
}
void sendCoordinates(int x, int y) {
    // Create a buffer to hold the two integers

    int coordinates[2] = { x, y };

    // Send the integers as a byte array
    send(client_socket, (char*)coordinates, sizeof(coordinates), 0);
}
// Serialize function to convert Player object to a byte buffer
void serializePlayer(const Player& player, std::vector<char>& buffer) {
    // Serialize the player's name (length + characters)
    int nameLength = player.name.size();
    buffer.insert(buffer.end(), (char*)&nameLength, (char*)&nameLength + sizeof(int)); // Add the length of the name
    buffer.insert(buffer.end(), player.name.begin(), player.name.end()); // Add the characters of the name

    // Serialize health
    buffer.insert(buffer.end(), (char*)&player.health, (char*)&player.health + sizeof(int)); // Add health

    // Serialize fieldShips
    buffer.insert(buffer.end(), &player.fieldShips[0][0], &player.fieldShips[0][0] + sizeof(player.fieldShips));

    // Serialize fieldEnemy
    buffer.insert(buffer.end(), &player.fieldEnemy[0][0], &player.fieldEnemy[0][0] + sizeof(player.fieldEnemy));
}

// Deserialize function to convert a byte buffer back to a Player object
Player deserializePlayer(const char* buffer, size_t size) {
    Player player;
    size_t offset = 0;

    // Deserialize the player's name length
    int nameLength;
    memcpy(&nameLength, buffer + offset, sizeof(int));
    offset += sizeof(int);

    // Deserialize the player's name
    player.name = std::string(buffer + offset, nameLength);
    offset += nameLength;

    // Deserialize health
    memcpy(&player.health, buffer + offset, sizeof(int));
    offset += sizeof(int);

    // Deserialize fieldShips
    memcpy(&player.fieldShips, buffer + offset, sizeof(player.fieldShips));
    offset += sizeof(player.fieldShips);

    // Deserialize fieldEnemy
    memcpy(&player.fieldEnemy, buffer + offset, sizeof(player.fieldEnemy));

    return player;
}
void receiveCoordinates(int& x, int& y) {
    // Create a buffer to receive the two integers
    int coordinates[2];

    // Receive the data from the client
    int recv_size = recv(client_socket, (char*)coordinates, sizeof(coordinates), 0);
    if (recv_size == SOCKET_ERROR) {
        std::cerr << "Receive failed. Error: " << WSAGetLastError() << std::endl;
        return;
    }

    // Unpack the received coordinates into x and y
    x = coordinates[0];
    y = coordinates[1];

    std::cout << "Received coordinates: x = " << x << ", y = " << y << std::endl;
}