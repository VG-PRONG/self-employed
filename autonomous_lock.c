#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <bluetooth/bluetooth.h>
#include <bluetooth/l2cap.h>
#include <sys/socket.h>
int main()
{
	 int server_fd, status;
	 struct sockaddr_l2 address = {0}; //o 0 e para não ficar com lixo de memoria
	 int addrlen = sizeof(address);
	 int opt = 1;
	 bdaddr_t  moto_vg;
	 str2ba("B8:98:AD:85:0B:2C", &moto_vg);
	 if ((server_fd = socket (AF_BLUETOOTH, SOCK_STREAM, BTPROTO_L2CAP))<0)
	 {
		 perror("Erro de socket");
		 close(server_fd);
		 exit(EXIT_FAILURE);
	 }
	 address.l2_family = AF_BLUETOOTH;
	 address.l2_psm = htobs(25);
	 address.l2_cid = 0;
	 bacpy(&address.l2_bdaddr, &moto_vg);
	 address.l2_bdaddr_type =  BDADDR_BREDR;
	 if ((status = connect (server_fd, (struct sockaddr*)&address, addrlen))< 0)
	 {
		 perror("connection failure");
		 close(server_fd);
		 exit(EXIT_FAILURE);
	 }
	 else
	 {
		 printf("connect\n");
	 }
	 close(server_fd);
	 return 0;
}
