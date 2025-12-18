#include<stdio.h>
#include<string.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<unistd.h>
int handle_client(int client_socket){
    ssize_t n =0;
    char buf[1024];
    const char* hello = "HTTP/1.0 200 OK\r\n\r\n<h1>Hello,world!<h1>"; 
printf("\n-----\n");
    while (1)
    {
        memset(buf, 0, sizeof(buf));
        n= read(client_socket,buf,sizeof(buf)-1);
    if (n<0)
    {
        perror("read(client)");
        return -1;
    }
    if(n == 0){
        printf("connection closed gracefull!\n");
       break;
    }
    printf("REQUEST:\n%s",buf);
    (void)write(client_socket,hello,strlen(hello));
    close(client_socket);
    break;
    }
    

printf("\n-----\n");

    return 0;
    
}
int main(int argc, char const *argv[])
{
    int rc =0;
    struct sockaddr_in bind_add;
    int tcp_socket =0;
    int ret =0;
int client_socket = 0;
    memset(&bind_add, 0, sizeof(bind_add));

 tcp_socket = socket(AF_INET,SOCK_STREAM,0);
if (tcp_socket <0)
{
perror("socket()") ;
return 1;

}

printf("socket creation successfull %d \n",tcp_socket);


bind_add.sin_port= htons(6969);
bind_add.sin_family=AF_INET;
bind_add.sin_addr.s_addr = INADDR_ANY;
int opt = 1;
setsockopt(tcp_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
 rc = bind(tcp_socket,  (const struct sockaddr*) &bind_add, sizeof(bind_add) );

if (rc<0)
{
    perror("bind()");
    ret =1;
    goto exit;
}
printf("bind successful\n");

rc = listen(tcp_socket, SOMAXCONN);
if (rc<0)
{
    perror("listen()");
    ret =1;
    goto exit;
}
printf("listen successful\n");



while (1)
{
    printf("waiting for connections....\n");
client_socket = accept(tcp_socket, NULL, NULL);
handle_client(client_socket);
printf("Connection Successful\n");
char buffer[100];
memset(buffer,0,sizeof(buffer));

}






exit:
close(tcp_socket);
return ret;

}
