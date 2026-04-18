#include <iostream>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <thread>
#include <cstring>
using namespace std;

void receiveMessage(int socket_doorway){
    char buffer[1024];
    while(true){
        int buffer_status = recv(socket_doorway, buffer, 1024, 0);
        if(buffer_status <= 0){
            cout << "Disconnected... \n";
            return;
        }
        cout << "\nYour friend: " << buffer <<"\n";
        memset(buffer, 0, 1024);
    }
}

void sendMessage(int socket_doorway){
    string message;
    while(true){
        cout << "Your message:";
        getline(cin, message);
        send(socket_doorway, message.c_str(), message.length(),0);
    }
}

int main(){
    int my_doorway = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080);

    inet_pton(AF_INET, "127.0.0.1", &server_address.sin_addr);
    int connection_status = connect(my_doorway, (struct sockaddr*)& server_address, sizeof(server_address));

    if(connection_status == 0){
        cout << "Connected to the server...\n";
    } else {
        cout << "Failed to connect to the server...\n";
        return -1;
    }
    thread receiver(receiveMessage, my_doorway);
    thread sender(sendMessage, my_doorway);

    receiver.join();
    sender.join();
    close(my_doorway);
    return 0;
}
