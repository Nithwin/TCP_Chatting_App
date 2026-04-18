#include <iostream>
#include <sys/socket.h>
#include <arpa/inet.h>
int main(){
    // AF_INET to tell to use ipv4
    // SOCK_STREAM this tell to use tcp
    // 0 choosing default tcp for sock_stream
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);

    // To hold internet data sockaddr_in
    struct sockaddr_in address;
    // Confirm to use ipv4
    address.sin_family = AF_INET;
    // Listen to all the Adress like wifi, ethernet
    address.sin_addr.s_addr = INADDR_ANY;
    // htons converts normal number to universal binary
    address.sin_port = htons(8080);

    ///
    bind(server_socket,(struct sockaddr*)&address, sizeof(address));

    listen(server_socket, 2);

    
    return 0;
}
