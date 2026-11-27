/*
Ryan Le
XA84294
CMSC 481
*/

#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdio.h>
#include <iostream>
#include <string>

#define DEFAULT_BUFFER_LENGTH 512

void attemptConnection(int &iResult, SOCKET &ConnectSocket, struct addrinfo* &ptr);

int main(int argc, char* argv[]) {
    if (argc != 3)
    {
        printf("IP address or port number is missing from call\n");
        return 1;
    }

    WSADATA wsaData;
    int iResult = WSAStartup(MAKEWORD(2,2), &wsaData);
    if (iResult != 0)
    {
        printf("WSAStartup() failed: %d\n", iResult);
        WSACleanup();
        return 1;
    }

    struct addrinfo *result = NULL, *ptr = NULL, hints; //creates address info structs for connection
    ZeroMemory(&hints, sizeof(hints)); //zero out connection requirement data
    hints.ai_family = AF_UNSPEC; //socket can use IPv4 or IPv4
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP; //socket uses TCP protocol

    printf("Getting list of addresses matching target address\n");
    iResult = getaddrinfo(argv[1], argv[2], &hints, &result); //creates linked list of addrinfo of target address
    if (iResult != 0)
    {
        printf("getaddrinfo() failed: %d\n", iResult);
        WSACleanup();
        return 1;
    }

    SOCKET ConnectSocket = INVALID_SOCKET;
    ptr = result;

    printf("Creating client socket endpoint\n");
    ConnectSocket = socket(result->ai_family, result->ai_socktype, result->ai_protocol); //creates a socket for target address
    if (ConnectSocket == INVALID_SOCKET)
    {
        printf("socket() failed: %d\n", WSAGetLastError());
        freeaddrinfo(result);
        WSACleanup();
        return 1;
    }

    attemptConnection(iResult, ConnectSocket, ptr); //tries to connect to target address using socket, goes down addrinfo list if failure
    if (iResult == SOCKET_ERROR)
    {
        printf("attemptConnection() failed: %d\n", iResult);
        closesocket(ConnectSocket);
        ConnectSocket = INVALID_SOCKET;
        freeaddrinfo(result);
        WSACleanup();
        return 1;
    }
    freeaddrinfo(result);

    //initialize communication variables
    char receivebuff[DEFAULT_BUFFER_LENGTH];
    std::string sendbuffstring;
    char *sendbuff = nullptr;

    do {
        //get user input
        std::getline(std::cin, sendbuffstring);
        if (sendbuff != nullptr)
        {
            delete[] sendbuff;
        }
        sendbuff = new char[sizeof(sendbuffstring) + 1];
        strncpy(sendbuff, sendbuffstring.c_str(), sizeof(sendbuffstring) + 1);

        //send data
        iResult = send(ConnectSocket, sendbuff, (int)strlen(sendbuff), 0);
        if (iResult == SOCKET_ERROR)
        {
            printf("send() failed: %d\n", WSAGetLastError());
            closesocket(ConnectSocket);
            WSACleanup();
            return 1;
        }

        //receives data
        iResult = recv(ConnectSocket, receivebuff, DEFAULT_BUFFER_LENGTH, 0);
        if (iResult == SOCKET_ERROR)
        {
            printf("recv() failed: %d\n", WSAGetLastError());
            closesocket(ConnectSocket);
            WSACleanup();
            return 1;
        }
        printf(receivebuff);
    } while (sendbuffstring != "exit");

    //closing connection + cleanup
    if (sendbuff != nullptr)
    {
        delete[] sendbuff;
    }
    closesocket(ConnectSocket);
    WSACleanup();

    return 0;

}

void attemptConnection(int &iResult, SOCKET &ConnectSocket, struct addrinfo* &ptr) {
    printf("Attempting to connect to address in list: %s\n", ptr->ai_canonname);
    iResult = connect(ConnectSocket, ptr->ai_addr, (int)ptr->ai_addrlen); //connects to target address using socket
    if (iResult == SOCKET_ERROR && ptr->ai_next != NULL) 
    {
        attemptConnection(iResult, ConnectSocket, ptr->ai_next); //test connection to next address in list
    }
}