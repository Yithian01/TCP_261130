#include <iostream>
#include "Packet.h"

#pragma comment(lib, "ws2_32")

int main()
{
	WSADATA wsaData;
	WSAStartup(MAKEWORD(2, 2), &wsaData);
	SOCKET ListenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	sockaddr_in ListenAddress{};
	ListenAddress.sin_family = AF_INET;
	ListenAddress.sin_addr.s_addr = inet_addr("192.168.0.5");
	ListenAddress.sin_port = htons(23033);

	bind(ListenSocket, (sockaddr*)&ListenAddress, sizeof(ListenAddress));
	listen(ListenSocket, 5);

	SOCKET ClientSocket = accept(ListenSocket, nullptr, nullptr);

	while (1)
	{
		// serialize, flatbufferm, 
		Packet SendPacket;

		SendPacket.Code = htons(MOVE);
		MovePacket Data;
		Data.SetPacket(4000, 3521);

		memcpy(&SendPacket.Data, &Data, sizeof(Data));
		//Length   Code    Data
		// [][]    [][]   [][][][]
		//         MOVE     X | Y
		SendPacket.SetLength(sizeof(Data)); // 총 8바이트

		send(ClientSocket, (char*)&SendPacket, sizeof(Data) + 4, 0);
	}


	shutdown(ClientSocket, SD_BOTH);
	closesocket(ClientSocket);
	closesocket(ListenSocket);
	WSACleanup();

	return 0;
}
