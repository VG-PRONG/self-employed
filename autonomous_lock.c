#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <bluetooth/bluetooth.h>
#include <bluetooth/hci.h>
#include <bluetooth/l2cap.h>
#include <bluetooth/hci_lib.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <gtk/gtk.h>
#include <libintl.h>
#include <locale.h>
int main()
{
	 int tracker_fd, status,reader_rssi;
	 struct sockaddr_l2 address = {0}; //o 0 e para não ficar com lixo de memoria
	struct sockaddr_hci addr = {0};
	uint16_t   handle;
	int addrl = sizeof(addr);
	 int addrlen = sizeof(address);
	 int opt = 1;
	 bdaddr_t  moto_vg;
	
	 str2ba("B8:98:AD:85:0B:2C", &moto_vg);
	while(1)
	{
		struct hci_conn_info_req *req = NULL;
		int8_t rssi = 0;
		int timeout = 1000;
        	if ((tracker_fd = socket (AF_BLUETOOTH, SOCK_STREAM, BTPROTO_L2CAP))<0)
	 	{
			 perror("Erro de socket");
			 close(tracker_fd);
			 sleep(3);
			continue;
		}
		 address.l2_family = AF_BLUETOOTH;
		 address.l2_psm = htobs(25);
		 address.l2_cid = 0;
		 bacpy(&address.l2_bdaddr, &moto_vg);
		 address.l2_bdaddr_type =  BDADDR_BREDR;
		 if ((status = connect (tracker_fd, (struct sockaddr*)&address, addrlen))< 0)
		 {
			 perror("connection failure");
			system("loginctl lock-session");
			 close(tracker_fd);
			//exit(EXIT_FAILURE);
			 sleep(5);
			continue;
		 }
		if ((reader_rssi = socket (AF_BLUETOOTH, SOCK_RAW, BTPROTO_HCI))< 0)
		{
			perror("RSSI socket error");
			close(tracker_fd);
			close(reader_rssi);
			sleep(5);
			continue;
		}
		addr.hci_family = AF_BLUETOOTH;
		addr.hci_dev = 0;
		addr.hci_channel = HCI_CHANNEL_RAW;
		if (bind(reader_rssi, (struct sockaddr*)&addr, sizeof(addr))< 0)
		{
			 perror("bind error");
			 close(tracker_fd);
			close(reader_rssi);
			sleep(5);
			continue;
		}
		if(!(req = malloc(sizeof(struct hci_conn_info_req) + sizeof(struct hci_conn_info))))
		{
			perror("Request error");
			close(tracker_fd);
			close(reader_rssi);
			sleep(5);
			continue;
		}
		bacpy (&req->bdaddr, &moto_vg);
		req->type = ACL_LINK;
		if(ioctl(reader_rssi, HCIGETCONNINFO, req)< 0)
		{
			perror("ioctl error");
			 close(tracker_fd);
			 close(reader_rssi);
			free(req);
			sleep(5);
			continue;
		}
		if (hci_read_rssi(reader_rssi, req->conn_info->handle, &rssi, timeout) < 0)
		{
			perror("error reading RSSI");
			close(tracker_fd);
			close(reader_rssi);
			free(req);
			sleep(5);
			continue;
		}
		else
		{
			printf(" RSSI: %d dBm\n", rssi);
		}
		if (rssi != 0)
		{
			system("loginctl lock-session");
		}
		if (rssi == 0)
		{
			system("loginctl unlock-session");
		}

		close(reader_rssi);
		 close(tracker_fd);
		free(req);
		sleep(5);
	}
	return 0;
}
