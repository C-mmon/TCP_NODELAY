//Writing a client with Nagle enabled
#include <netinet/in.h>
#include <sys/socket.h>
#include <stdio.h>
#include <netinet/tcp.h>    
#include <unistd.h>
#include <time.h>

long getTimeInMicroseconds()
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000000 + ts.tv_nsec / 1000;
}

#define PORT 8080

int main()
{
    //AF INET means IPv4
    //SOCK STREAM means TCP
    int sock_fd = socket(AF_INET, SOCK_STREAM, 0);


    int one = 1;
    setsockopt(sock_fd, IPPROTO_TCP, TCP_NODELAY, &one, sizeof(one)); // Disable Nagle's algorithm

    struct sockaddr_in server_addr;

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT); // Port number. host to network short

    //INADDR_LOOPBACK is used for loopback address
    server_addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK); //connect to localhost

    connect(sock_fd, (struct sockaddr*)&server_addr, sizeof(server_addr));

    char msg = 'x';

    for(int i =0; i< 100; i++)
    {
        long t1 = getTimeInMicroseconds();
        send(sock_fd, &msg, sizeof(msg), 0);
        long t2 = getTimeInMicroseconds();
        printf("Sent byte %d, time taken: %ld microseconds\n", i, t2 - t1);
        usleep(1000); // 1 millisecond delay
    }

    close(sock_fd);
    return 0;
}

