#define _CRT_SECURE_NO_WARNINGS
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <iostream>
#include <WinSock2.h>
#include <Windows.h>

#pragma comment(lib, "ws2_32.lib")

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

	FILE* OutFile = fopen("image_copy.png", "wb");

	int RecvBytes = 0;
	do
	{
		char Buffer[1024] = { 0, };
		RecvBytes = recv(ClientSocket, Buffer, sizeof(Buffer), 0);
		if (RecvBytes <= 0)
		{
			break;
		}
		size_t WriteSize = fwrite(Buffer, sizeof(char), RecvBytes, OutFile);
	} while (RecvBytes > 0);

	fclose(OutFile);

	shutdown(ClientSocket, SD_BOTH);
	closesocket(ClientSocket);
	closesocket(ListenSocket);
	WSACleanup();

	return 0;
}
