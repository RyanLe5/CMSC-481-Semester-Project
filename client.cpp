/*
Ryan Le
XA84294
CMSC 481
*/

#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdio.h>

void attemptConnection(int &iResult, SOCKET &ConnectSocket, struct addrinfo* &ptr);

int main(int argc, char* argv[]) {
    WSADATA wsaData;
    int iResult = WSAStartup(MAKEWORD(2,2), &wsaData);
    if (iResult != 0)
    {
        printf("WSAStartup() failed: %d\n", iResult);
        WSACleanup();
        return 1;
    }

    struct addrinfo *result = NULL, *ptr = NULL, hints; //creates sockets for communication
    ZeroMemory(&hints, sizeof(hints));
    hints.ai_family = AF_UNSPEC; //socket can use IPv4 or IPv6
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP; //socket uses TCP protocol

    iResult = getaddrinfo(argv[1], argv[2], &hints, &result); //creates linked list of addrinfo of target address
    if (iResult != 0)
    {
        printf("getaddrinfo() failed: %d\n", iResult);
        WSACleanup();
        return 1;
    }

    SOCKET ConnectSocket = INVALID_SOCKET;
    ptr = result;
    ConnectSocket = socket(ptr->ai_family, ptr->ai_socktype, ptr->ai_protocol); //creates a socket for target address
    if (ConnectSocket == INVALID_SOCKET)
    {
        printf("socket() failed: %ld\n", WSAGetLastError());
        freeaddrinfo(result);
        WSACleanup();
        return 1;
    }

    attemptConnection(iResult, ConnectSocket, ptr); //tries to connect to target address using socket, goes down addrinfo list if failure

    freeaddrinfo(result);

    if (ConnectSocket == INVALID_SOCKET)
    {
        printf("Server connection failed!\n");
        WSACleanup();
        return 1;
    }

    return 0;

}

void attemptConnection(int &iResult, SOCKET &ConnectSocket, struct addrinfo* &ptr) {
    iResult = connect(ConnectSocket, ptr->ai_addr, (int)ptr->ai_addrlen); //connects to target address using socket
    if (iResult == SOCKET_ERROR)
    {
        if (ptr->ai_next != nullptr)
        {
            attemptConnection(iResult, ConnectSocket, ptr->ai_next);
        }
        else
        {
            closesocket(ConnectSocket);
            ConnectSocket = INVALID_SOCKET;
        }
    }
}