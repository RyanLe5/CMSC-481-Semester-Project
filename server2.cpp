/*
Ryan Le
XA84294
CMSC 481
*/

#include <stdio.h>
#include <iostream>
#include <string>
#include <fstream>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <fcntl.h>
#include <errno.h>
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

    int iResult;

    struct addrinfo *result = NULL, hints; //creates address info structs for connection
    memset(&hints, 0, sizeof(hints)); //zero out connection requirement data
    hints.ai_family = AF_INET; //socket can use IPv4 or IPv4
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP; //socket uses TCP protocol
    hints.ai_flags = AI_PASSIVE;

    iResult = getaddrinfo(NULL, argv[1], &hints, &result); //creates addrinfo structure to create socket endpoint
    if (iResult != 0)
    {
        printf("getaddrinfo() failed: %d\n", iResult);
        return 1;
    }

    int ListenSocket = -1;
    ListenSocket = socket(result->ai_family, result->ai_socktype, result->ai_protocol);
    if (ListenSocket < 0)
    {
        printf("socket() failed: %d\n", errno);
        freeaddrinfo(result);
        return 1;
    }

    iResult = bind(ListenSocket, result->ai_addr, (int)result->ai_addrlen);
    if (iResult < 0)
    {
        printf("bind() failed: %d\n", errno);
        freeaddrinfo(result);
        close(ListenSocket);
        return 1;
    }
    freeaddrinfo(result);

    if (listen(ListenSocket, SOMAXCONN) < 0)
    {
        printf("listen() failed: %d\n", errno);
        close(ListenSocket);
        return 1;
    }

    pid_t pid;
    int ClientSocket = -1; //for accepting clients on the socket

    do
    {
        int ChildClientSocket = -1;

        ChildClientSocket = accept(ListenSocket, NULL, NULL); //goes to accept a client
        if (ChildClientSocket < 0)
        {
            printf("accept() failed: %d\n", errno);
            close(ListenSocket);
            return 1;
        }

        pid = fork(); //forks child process after connection is accepted

        if (pid < 0) //case if fork failure
        {
            printf("fork() failed\n");
            return 1;
        }
        else if (pid == 0) //case if child process
        {
            ClientSocket = ChildClientSocket; //sets ClientSocket after accepted and forked
            close(ListenSocket); //closes socket once connection is established
        }
    } while (pid > 0);

    printf("Connected with client socket %d\n", ClientSocket);

    std::ifstream file("dictionary.json");
    if (!file.is_open())
    {
        printf("dictionary.json initialization failed\n");
        close(ListenSocket);
        return 1;
    }

    json data = json::parse(file);

    char receivebuff[DEFAULT_BUFFER_LENGTH];
    std::string receivestring;
    char defaultsendstring[] = "Word is not in dictionary.";

    do {
        //receives data
        iResult = recv(ClientSocket, receivebuff, DEFAULT_BUFFER_LENGTH, 0);
        if (iResult <= 0)
        {
            if (iResult == 0)
            {
                printf("Client socket %d disconnected\n", ClientSocket);
            }
            else
            {
                printf("recv() from client socket %d failed: %d\n", ClientSocket, errno);
            }
            close(ClientSocket);
            return 1;
        }
        printf("Client socket %d sent message: %s\n", ClientSocket, receivebuff);
        receivestring = receivebuff;

        //sends data
        if (data.contains(receivestring))
        {
            printf("Sending reply: %s\n", data[receivebuff].get<std::string>().c_str());
            iResult = send(ClientSocket, data[receivebuff].get<std::string>().c_str(), data[receivebuff].get<std::string>().size() + 1, 0);
            if (iResult <= 0)
            {
                if (iResult == 0)
                {
                    printf("Client socket %d disconnected\n", ClientSocket);
                }
                else
                {
                    printf("send() to client socket %d failed: %d\n", ClientSocket, errno);
                }
                close(ClientSocket);
                return 1;
            }
        }
        else
        {
            printf("Sending reply: %s\n", defaultsendstring);
            iResult = send(ClientSocket, defaultsendstring, (int)sizeof(defaultsendstring), 0);
            if (iResult <= 0)
            {
                if (iResult == 0)
                {
                    printf("Client socket %d disconnected\n", ClientSocket);
                }
                else
                {
                    printf("send() to client socket %d failed: %d\n", ClientSocket, errno);
                }
                close(ClientSocket);
                return 1;
            }
        }
    } while (iResult > 0);

    close(ClientSocket);

    return 0;
}