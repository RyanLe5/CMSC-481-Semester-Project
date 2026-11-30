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

    //listen socket initialization for listening for new connections
    SOCKET ListenSocket = INVALID_SOCKET;
    ListenSocket = socket(result->ai_family, result->ai_socktype, result->ai_protocol);
    if (ListenSocket == INVALID_SOCKET)
    {
        printf("socket() failed: %d\n", WSAGetLastError());
        freeaddrinfo(result);
        WSACleanup();
        return 1;
    }

    //binding address to listen socket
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

    //listening with listen socket for new connections
    if (listen(ListenSocket, SOMAXCONN) == SOCKET_ERROR)
    {
        printf("listen() failed: %d\n", WSAGetLastError());
        closesocket(ListenSocket);
        WSACleanup();
        return 1;
    }

    //parsing dictionary with definitions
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

    //file descriptor set for storing established connections/sockets
    fd_set fullsocketset;
    FD_ZERO(&fullsocketset);
    FD_SET(ListenSocket, &fullsocketset);

    do {
        //copies full set into a new set
        fd_set socketset = fullsocketset;

        //selects all sockets that are ready
        int readysockets = select(0, &socketset, NULL, NULL, NULL);
        if (readysockets == SOCKET_ERROR)
        {
            printf("select() failed: %d", WSAGetLastError());
            return 1;
        }

        //loops through all ready sockets
        for (u_int i = 0; i < socketset.fd_count; i++)
        {
            SOCKET sock = socketset.fd_array[i];

            //case if sock is the listen socket for new connections
            if (sock == ListenSocket)
            {
                SOCKET newsock = accept(ListenSocket, NULL, NULL); //goes to accept a client
                if (newsock == INVALID_SOCKET)
                {
                    printf("accept() failed: %d\n", WSAGetLastError());
                    for (u_int i = 0; i < fullsocketset.fd_count; i++)
                    {
                        closesocket(fullsocketset.fd_array[i]);
                    }
                    WSACleanup();
                    return 1;
                }
                FD_SET(newsock, &fullsocketset);
                printf("Connected with client socket number %llu\n", (unsigned long long)newsock);
            }
            else //case if sock is an established connection
            {
                //receives data
                iResult = recv(sock, receivebuff, DEFAULT_BUFFER_LENGTH, 0);
                if (iResult == SOCKET_ERROR)
                {
                    //case if client disconnects
                    if (WSAGetLastError() == WSAECONNRESET)
                    {
                        printf("Client socket %llu disconnected\n", (unsigned long long)sock);
                    }
                    else //other errors
                    {
                        printf("recv() from client socket %llu failed: %d\n", (unsigned long long)sock, WSAGetLastError());
                    }
                    closesocket(sock);
                    FD_CLR(sock, &fullsocketset);
                }
                printf("Client socket %llu sent message: %s\n", (unsigned long long)sock, receivebuff);
                receivestring = receivebuff;

                //sends data
                if (data.contains(receivestring)) //case if word is found in dictionary
                {
                    printf("Sending reply: %s\n", data[receivebuff].get<std::string>().c_str());
                    iResult = send(sock, data[receivebuff].get<std::string>().c_str(), data[receivebuff].get<std::string>().size() + 1, 0);
                    if (iResult == SOCKET_ERROR)
                    {
                        //case if client disconnects
                        if (WSAGetLastError() == WSAECONNRESET)
                        {
                            printf("Client socket %llu disconnected\n", (unsigned long long)sock);
                        }
                        else //other errors
                        {
                            printf("send() to client socket %llu failed: %d\n", (unsigned long long)sock, WSAGetLastError());
                        }
                        closesocket(sock);
                        FD_CLR(sock, &fullsocketset);
                    }
                }
                else //case if word is not in dictionary
                {
                    printf("Sending reply: %s\n", defaultsendstring);
                    iResult = send(sock, defaultsendstring, (int)sizeof(defaultsendstring), 0);
                    if (iResult == SOCKET_ERROR)
                    {
                        //case if client disconnects
                        if (WSAGetLastError() == WSAECONNRESET)
                        {
                            printf("Client socket %llu disconnected\n", (unsigned long long)sock);
                        }
                        else //other errors
                        {
                            printf("send() to client socket %llu failed: %d\n", (unsigned long long)sock, WSAGetLastError());
                        }
                        closesocket(sock);
                        FD_CLR(sock, &fullsocketset);
                    }
                }
            }
        }
    } while (1);

    for (u_int i = 0; i < fullsocketset.fd_count; i++)
    {
        closesocket(fullsocketset.fd_array[i]);
    }
    WSACleanup();

    return 0;
}