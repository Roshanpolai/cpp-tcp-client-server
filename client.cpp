#include <iostream>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

using namespace std;

int main() {

    // Create socket
    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket == -1) {
        cerr << "Socket creation failed\n";
        return 1;
    }

    // Server address
    sockaddr_in serverAddress{};

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);

    inet_pton(
        AF_INET,
        "127.0.0.1",
        &serverAddress.sin_addr
    );

    // Connect
    if (connect(
            clientSocket,
            (struct sockaddr*)&serverAddress,
            sizeof(serverAddress)
        ) == -1) {

        cerr << "Connection failed\n";
        close(clientSocket);
        return 1;
    }

    cout << "Connected to server!\n";

    // Communication loop
    while (true) {

        string message;

        cout << "You: ";
        getline(cin, message);

        // Send message
        send(
            clientSocket,
            message.c_str(),
            message.length(),
            0
        );

        // Receive response
        char buffer[1024] = {};

        int bytesReceived = recv(
            clientSocket,
            buffer,
            sizeof(buffer) - 1,
            0
        );

        if (bytesReceived <= 0) {
            cout << "Server disconnected.\n";
            break;
        }

        cout << "Server: " << buffer << endl;

        if (message == "exit") {
            break;
        }
    }

    close(clientSocket);

    return 0;
}