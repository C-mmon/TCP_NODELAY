#include <netinet/in.h>
#include <sys/socket.h>
#include <stdio.h>
#include <unistd.h> 


#define BUF_SIZE 64

int main()
{
    //we have two socket over here, one is listening socket and other one is connected socket

    //AF INET means IPv4
    //SOCK STREAM means TCP
    //create a socket, ipv4, tcp and default protocol
    //the first socket only tries to listern for connection, is someone trying to connect to us
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    //we need to tell the kernel, if someone connects to port 8080, we want to accept the connection
    struct sockaddr_in addr;

    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY; // Accept connections from any IP address
    addr.sin_port = htons(8080); // Port number. host to network short

    bind(server_fd, (struct sockaddr*)&addr, sizeof(addr));

    //start listening for connections
    listen(server_fd, 1); // 1 means that we can have 1 pending connection in the queue
    //private room for the visitor
    //the kernel will first see a syn in the given port, then it will send a syn-ack
    //then when the client sends an ack, the connection is established and accept returns
    printf("Server is listening on port 8080\n");

    //a single coket cannot have multiple connections
    // it will have source ip and port and destination ip and port

    //the below file desciptor is only created after the handshake is completed and application calls 
    
    int client_fd = accept(server_fd, NULL, NULL);
    printf("Client connected\n");
    char buf[BUF_SIZE];
    while(1)
    {
        int n = read(client_fd, buf, sizeof(buf));
        if(n <= 0)
        {
            break;
        }
        usleep(2000); // 2 millisecond delay
    }

    close(client_fd);
    close(server_fd);
    return 0;
}
