#include <iostream>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <cstring>
#include <unistd.h>
#include <thread>
using namespace std;

void receiveMessages(int socket_doorway){
    char buffer[1024];
    while(true){
        int byte_received = recv(socket_doorway, buffer, 1024, 0);
        if(byte_received <= 0){
            cout << "Disconnected...\n";
            return;
        }
        cout << "\nYour Friend: " << buffer << "\n";
        memset(buffer, 0, 1024);
    }
}

void sendMessage(int socket_doorway){
    string message;
    while(true){
        cout << "Your Message: ";
        getline(cin, message);
        send(socket_doorway, message.c_str(), message.length(), 0);

    }   
}

int main(){
    int my_doorway = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in my_address;
    my_address.sin_family = AF_INET;
    my_address.sin_addr.s_addr = INADDR_ANY;
    my_address.sin_port = htons(8080);
    int bind_status = bind(my_doorway, (struct sockaddr*)& my_address, sizeof(my_address));
    if(bind_status == 0){
        cout << "Bound to Port 8080...";
    } else {
        cout << "Failed to connected...";
    }
    listen(my_doorway, 3);

    cout << "Server is listening... \n";
    int caller_doorway = accept(my_doorway, nullptr, nullptr);
    cout << "Someone successfully connected! \n";
    
    thread receiver(receiveMessages, caller_doorway);
    thread sender(sendMessage, caller_doorway);

    receiver.join();
    sender.join();

    close(caller_doorway);
    close(my_doorway);
    return 0;
}