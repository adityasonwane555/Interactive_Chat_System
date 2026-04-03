#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <thread>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

SOCKET sock;

// Thread function: receive messages
void receiveMessages() {
    char buffer[1024];

    while (true) {
        memset(buffer, 0, sizeof(buffer));
        int bytes = recv(sock, buffer, 1024, 0);

        if (bytes <= 0) break;

        cout << "\nServer: " << buffer << endl;
    }
}

int main() {
    WSADATA wsa;
    struct sockaddr_in serv_addr;

    WSAStartup(MAKEWORD(2, 2), &wsa);

    sock = socket(AF_INET, SOCK_STREAM, 0);

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);

    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr));

    cout << "Connected to server!" << endl;

    // Start receiver thread
    thread recvThread(receiveMessages);

    string message;

    while (true) {
        getline(cin, message);

        send(sock, message.c_str(), message.length(), 0);

        if (message == "exit") break;
    }

    closesocket(sock);
    WSACleanup();

    recvThread.join();

    return 0;
}