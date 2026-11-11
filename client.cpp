/*
Ryan Le
XA84294
CMSC 481
*/

#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdio.h>

int main(int argc, char* argv[]) {
    WSADATA wsaData;
    int iResult = WSAStartup(MAKEWORD(2,2), &wsaData);

    struct addrinfo *result = nullptr, *ptr = nullptr, hints; //creates sockets for communication
    ZeroMemory(&hints, sizeof(hints));
    hints.ai_family = AF_UNSPEC; //socket can use IPv4 or IPv6
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP; //socket uses TCP protocol

    iResult = getaddrinfo(argv[1], argv[2], &hints, &result);

    return 0;
}