#define _CRT_SECURE_NO_WARNINGS
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <iostream>
#include <WinSock2.h>

#pragma comment(lib, "ws2_32.lib")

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

	FILE* ImageFile = fopen("image.png", "rb");

	while (!feof(ImageFile))
	{
		char Buffer[1024] = { 0, };
		size_t ReadSize = fread(Buffer, sizeof(char), sizeof(Buffer), ImageFile);

		int SentBytes = send(ServerSocket, Buffer, ReadSize, 0);
	}

	fclose(ImageFile);


	shutdown(ServerSocket, SD_BOTH);
	closesocket(ServerSocket);
	WSACleanup();

	return 1;
}
