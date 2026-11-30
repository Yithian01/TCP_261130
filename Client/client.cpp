#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include "Packet.h"
#include <conio.h>

int main()
{
	WSADATA wsaData;
	if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
		return 1;

	SOCKET ServerSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	sockaddr_in ServerAddress{};
	ServerAddress.sin_family = AF_INET;
	ServerAddress.sin_addr.s_addr = inet_addr("192.168.0.5");
	ServerAddress.sin_port = htons(23033);

	connect(ServerSocket, (sockaddr*)&ServerAddress, sizeof(ServerAddress));

	int X = 10;
	int Y = 10;
	int MoveSpeed = 10;

	while (1)
	{
		int KeyCode = _getch();

		if (KeyCode == 'w')
		{
			Y--;
		}
		if (KeyCode == 's')
		{
			Y++;
		}
		if (KeyCode == 'a')
		{
			X--;
		}
		if (KeyCode == 'd')
		{
			X++;
		}

		// serialize, flatbufferm, S
		Packet SendPacket;

		SendPacket.Code = htons(MOVE);
		MovePacket Data;
		Data.SetPacket(X, Y);

		memcpy(&SendPacket.Data, &Data, sizeof(Data));
		//Length   Code    Data
		// [][]    [][]   [][][][]
		//         MOVE     X | Y
		SendPacket.SetLength(sizeof(Data)); // 총 8바이트

		send(ServerSocket, (char*)&SendPacket, sizeof(Data) + 4, 0);
	}

	//while (1)
	//{
	//	Packet RecvData;
	//	recv(ServerSocket, (char*)&RecvData.Length, 2, MSG_WAITALL);
	//	recv(ServerSocket, (char*)&RecvData.Code, 2, MSG_WAITALL);
	//	recv(ServerSocket, (char*)&RecvData.Data, ntohs(RecvData.Length), MSG_WAITALL);

	//	MovePacket Data;
	//	memcpy(&Data, &RecvData.Data, ntohs(RecvData.Length));

	//	printf("X = %d ", ntohs(Data.X));
	//	printf("Y = %d\n", ntohs(Data.Y));
	//}

	shutdown(ServerSocket, SD_BOTH);
	closesocket(ServerSocket);
	WSACleanup();

	return 1;
}
