#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

using namespace std;

int main()
{
    // 1. Create socket
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket == -1)
    {
        cout << "Socket creation failed!" << endl;
        return 1;
    }

    cout << "Socket created successfully!" << endl;

    // 2. Specify server address
    sockaddr_in serverAddress{};

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    // 3. Bind socket to IP and port
    if (bind(serverSocket,
             (struct sockaddr*)&serverAddress,
             sizeof(serverAddress)) == -1)
    {
        cout << "Bind failed!" << endl;
        close(serverSocket);
        return 1;
    }

    cout << "Bind successful!" << endl;

    // 4. Listen for clients
    if (listen(serverSocket, 5) == -1)
    {
        cout << "Listen failed!" << endl;
        close(serverSocket);
        return 1;
    }

    cout << "Waiting for client..." << endl;

    // 5. Accept client connection
    int clientSocket = accept(serverSocket, nullptr, nullptr);

    if (clientSocket == -1)
    {
        cout << "Accept failed!" << endl;
        close(serverSocket);
        return 1;
    }

    cout << "Client connected!" << endl;

    // 6. Receive data
    char buffer[1024] = {0};

    int bytesReceived = recv(
        clientSocket,
        buffer,
        sizeof(buffer) - 1,
        0
    );

    if (bytesReceived > 0)
    {
        buffer[bytesReceived] = '\0';

        cout << "Message from client: "
             << buffer << endl;
    }

    // 7. Close client socket
    close(clientSocket);

    // 8. Close server socket
    close(serverSocket);

    return 0;
}