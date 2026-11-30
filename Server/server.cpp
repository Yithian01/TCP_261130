#define _CRT_SECURE_NO_WARNINGS
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <iostream>
#include <WinSock2.h>
#include <Windows.h>

#pragma comment(lib, "ws2_32.lib")

bool ReceiveImage(SOCKET socket)
{
	u_long size;
	if (recv(socket, reinterpret_cast<char*>(&size), sizeof(size), MSG_WAITALL) != sizeof(size))
		return false;
	u_long remaining = ntohl(size);
	if (remaining == 0)
		return false;

	const char* outputPath = "C:/Work/Cpp/TCP_261130/Server/Image.png";
	const char* partialPath = "C:/Work/Cpp/TCP_261130/Server/Image.png.part";
	FILE* file = fopen(partialPath, "wb");
	if (!file)
	{
		std::cerr << "Could not open " << partialPath << '\n';
		return false;
	}

	char buffer[8192];
	while (remaining > 0)
	{
		int chunkSize = remaining < sizeof(buffer) ? static_cast<int>(remaining) : sizeof(buffer);
		int received = recv(socket, buffer, chunkSize, 0);
		if (received <= 0 || fwrite(buffer, 1, received, file) != received)
			break;
		remaining -= received;
	}

	bool closed = fclose(file) == 0;
	if (remaining == 0 && closed && MoveFileExA(partialPath, outputPath, MOVEFILE_REPLACE_EXISTING))
		return true;

	remove(partialPath);
	return false;
}

int main()
{
	WSADATA wsaData;
	WSAStartup(MAKEWORD(2, 2), &wsaData);

	SOCKET listenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	sockaddr_in listenAddress{};
	listenAddress.sin_family = AF_INET;
	listenAddress.sin_addr.s_addr = inet_addr("192.168.0.5");
	listenAddress.sin_port = htons(23033);

	bind(listenSocket, (sockaddr*)&listenAddress, sizeof(listenAddress));
	listen(listenSocket, 5);

	SOCKET clientSocket = accept(listenSocket, nullptr, nullptr);

	const char SendBuffer[] = "연결했음";
	send(clientSocket, SendBuffer, sizeof(SendBuffer), 0);

	ReceiveImage(clientSocket);

	closesocket(clientSocket);
	closesocket(listenSocket);
	WSACleanup();

	return 0;
}
