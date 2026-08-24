// Include header Files
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

using namespace std;

int main()
{
    // 1. Create A Socket 
    int serverSocket=socket(AF_INET,SOCK_STREAM,0);
    if(serverSocket==-1)
    {
        cout<<"Server creation failed !"<< endl;
        return 1;
        
    }
    else
    {
        cout<< "Server Created Successfuly "<< endl;
        
    }
    
    // 2. Defines Server Address
    sockaddr_in serverAddress;
    memset(&serverAddress, 0, sizeof(serverAddress));

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_ANY;
    
    // 3. Bind server To IP And Port 
    if(bind(serverSocket,(struct sockaddr*)&serverAddress,sizeof(serverAddress))==-1)
    {
        cout << "Bind failed!" << endl;
        close(serverSocket);
        return 1;
    }
    else{
        cout << "Bind successful." << endl;
        
    }
    
    // 4.Listen For the Clients 
    listen(serverSocket,5);
    cout << "Waiting for client..." << endl;
    // 5. Accept the Client connection 
    int clientSocket=accept(serverSocket,nullptr,nullptr);
    
    if (clientSocket == -1) {
        cout << "Accept failed!" << endl;
        close(serverSocket);
        return 1;
    }

    cout << "Client connected!" << endl;
    
    // 6. Receive Message 
    char buffer[1024]={0};
    recv(clientSocket, buffer, sizeof(buffer), 0);
    cout << "Client: " << buffer << endl;
    
    
     // 7. Send response
    string message = "Hello from server!";
    send(clientSocket, message.c_str(), message.length(), 0);

    // 8. Close sockets
    close(clientSocket);
    close(serverSocket);

    

    
    return 0;
    
}