#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

using namespace std;

int main()
{
    // 1. Create socket
    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket == -1)
    {
        cout << "Socket creation failed!" << endl;
        return 1;
    }

    // 2. Specify server address
    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    // 3. Connect to server
    if (connect(clientSocket,
                (struct sockaddr*)&serverAddress,
                sizeof(serverAddress)) == -1)
    {
        cout << "Connection failed!" << endl;
        close(clientSocket);
        return 1;
    }

    cout << "Connected to server!" << endl;

    // 4. Take message from user
    string message;

    cout << "Enter message: ";
    getline(cin, message);

    // 5. Send message
    send(clientSocket, message.c_str(), message.length(), 0);

    // 6. Receive response
    char buffer[1024] = {0};

    recv(clientSocket, buffer, sizeof(buffer), 0);

    cout << "Server: " << buffer << endl;

    // 7. Close socket
    close(clientSocket);

    return 0;
}