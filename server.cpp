#include <iostream>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

using namespace std;

int main() {

    // Create server socket
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket == -1) {
        cerr << "Socket creation failed\n";
        return 1;
    }

    // Server address
    sockaddr_in serverAddress{};

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr = INADDR_ANY;
    serverAddress.sin_port = htons(8080);

    // Bind
    if (bind(serverSocket,
             (struct sockaddr*)&serverAddress,
             sizeof(serverAddress)) == -1) {

        cerr << "Bind failed\n";
        close(serverSocket);
        return 1;
    }

    // Listen
    if (listen(serverSocket, 5) == -1) {
        cerr << "Listen failed\n";
        close(serverSocket);
        return 1;
    }

    cout << "Server listening on port 8080...\n";

    // Accept client
    int clientSocket = accept(serverSocket, nullptr, nullptr);

    if (clientSocket == -1) {
        cerr << "Accept failed\n";
        close(serverSocket);
        return 1;
    }

    cout << "Client connected!\n";

    // Communication loop
    while (true) {
        char buffer[1024] = {};

        int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1,0);

        // Client disconnected
        if (bytesReceived <= 0) {
            cout << "Client disconnected.\n";
            break;
        }

        cout << "Client: " << buffer << endl;

        // Exit condition
        if (strcmp(buffer, "exit") == 0) {
            const char* response = "Goodbye!";
            send(clientSocket, response, strlen(response), 0);
            break;
        }

        // Send response
        const char* response = "Message received!";

        send(
            clientSocket,
            response,
            strlen(response),
            0
        );
    }

    close(clientSocket);
    close(serverSocket);

    cout << "Server stopped.\n";

    return 0;
}