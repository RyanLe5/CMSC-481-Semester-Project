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
#include <fstream>
#include <unistd.h>
#include "json.hpp"

using json = nlohmann::json;

#define DEFAULT_BUFFER_LENGTH 16384

int main(int argc, char* argv[])
{
    if (argc != 2)
    {
        printf("Port number is missing from call\n");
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

    struct addrinfo *result = NULL, hints; //creates address info structs for connection
    ZeroMemory(&hints, sizeof(hints)); //zero out connection requirement data
    hints.ai_family = AF_INET; //socket can use IPv4 or IPv4
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP; //socket uses TCP protocol
    hints.ai_flags = AI_PASSIVE;

    iResult = getaddrinfo(NULL, argv[1], &hints, &result); //creates addrinfo structure to create socket endpoint
    if (iResult != 0)
    {
        printf("getaddrinfo() failed: %d\n", iResult);
        WSACleanup();
        return 1;
    }

    SOCKET ListenSocket = INVALID_SOCKET;
    ListenSocket = socket(result->ai_family, result->ai_socktype, result->ai_protocol);
    if (ListenSocket == INVALID_SOCKET)
    {
        printf("socket() failed: %d\n", WSAGetLastError());
        freeaddrinfo(result);
        WSACleanup();
        return 1;
    }

    iResult = bind(ListenSocket, result->ai_addr, (int)result->ai_addrlen);
    if (iResult == SOCKET_ERROR)
    {
        printf("bind() failed: %d\n", WSAGetLastError());
        freeaddrinfo(result);
        closesocket(ListenSocket);
        WSACleanup();
        return 1;
    }
    freeaddrinfo(result);

    if (listen(ListenSocket, SOMAXCONN) == SOCKET_ERROR)
    {
        printf("listen() failed: %d\n", WSAGetLastError());
        closesocket(ListenSocket);
        WSACleanup();
        return 1;
    }

    pid_t pid;
    SOCKET ClientSocket = INVALID_SOCKET; //for accepting clients on the socket

    do
    {
        SOCKET ChildClientSocket = INVALID_SOCKET;

        ChildClientSocket = accept(ListenSocket, NULL, NULL); //goes to accept a client
        if (ChildClientSocket == INVALID_SOCKET)
        {
            printf("accept() failed: %d\n", WSAGetLastError());
            closesocket(ListenSocket);
            WSACleanup();
            return 1;
        }

        pid = fork(); //forks child process after connection is accepted

        if (pid < 0)
        {
            printf("fork() failed\n");
            return 1;
        }
        else if (pid == 0)
        {
            ClientSocket = ChildClientSocket; //sets ClientSocket after accepted and forked
            closesocket(ListenSocket); //closes socket once connection is established
        }
    } while (pid > 0);

    printf("Connected with client\n");

    std::ifstream file("dictionary.json");
    if (!file.is_open())
    {
        printf("dictionary.json initialization failed\n");
        closesocket(ListenSocket);
        WSACleanup();
        return 1;
    }

    json data = json::parse(file);

    char receivebuff[DEFAULT_BUFFER_LENGTH];
    std::string receivestring;
    char defaultsendstring[] = "Word is not in dictionary.";

    do {
        //receives data
        iResult = recv(ClientSocket, receivebuff, DEFAULT_BUFFER_LENGTH, 0);
        if (iResult == SOCKET_ERROR)
        {
            printf("recv() failed: %d\n", WSAGetLastError());
            closesocket(ClientSocket);
            WSACleanup();
            return 1;
        }
        printf("Client sent message: %s\n", receivebuff);
        receivestring = receivebuff;

        //sends data
        if (data.contains(receivestring))
        {
            printf("Sending reply: %s\n", data[receivebuff].get<std::string>().c_str());
            iResult = send(ClientSocket, data[receivebuff].get<std::string>().c_str(), data[receivebuff].get<std::string>().size() + 1, 0);
            if (iResult == SOCKET_ERROR)
            {
                printf("send() failed: %d\n", WSAGetLastError());
                closesocket(ClientSocket);
                WSACleanup();
                return 1;
            }
        }
        else
        {
            printf("Sending reply: %s\n", defaultsendstring);
            iResult = send(ClientSocket, defaultsendstring, (int)sizeof(defaultsendstring), 0);
            if (iResult == SOCKET_ERROR)
            {
                printf("send() failed: %d\n", WSAGetLastError());
                closesocket(ClientSocket);
                WSACleanup();
                return 1;
            }
        }
    } while (iResult > 0);

    closesocket(ClientSocket);
    WSACleanup();

    return 0;
}