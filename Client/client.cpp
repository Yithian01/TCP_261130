#define _CRT_SECURE_NO_WARNINGS
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <iostream>
#include <WinSock2.h>

#pragma comment(lib, "ws2_32.lib")

bool SendAll(SOCKET socket, const char* data, int size)
{
	while (size > 0)
	{
		int sent = send(socket, data, size, 0);
		if (sent <= 0)
			return false;
		data += sent;
		size -= sent;
	}
	return true;
}

bool SendImage(SOCKET socket)
{
	FILE* file = fopen("C:/Work/Cpp/TCP_261130/Client/Image.png", "rb");
	if (!file)
	{
		std::cerr << "Could not open Client/Image.png.\n";
		return false;
	}

	long fileSize = fseek(file, 0, SEEK_END) == 0 ? ftell(file) : -1;
	bool sent = fileSize > 0 && fseek(file, 0, SEEK_SET) == 0;
	if (sent)
	{
		u_long size = htonl(static_cast<u_long>(fileSize));
		sent = SendAll(socket, reinterpret_cast<const char*>(&size), sizeof(size));
	}

	char buffer[8192];
	while (sent && fileSize > 0)
	{
		int chunkSize = fileSize < sizeof(buffer) ? static_cast<int>(fileSize) : sizeof(buffer);
		sent = fread(buffer, 1, chunkSize, file) == chunkSize
			&& SendAll(socket, buffer, chunkSize);
		fileSize -= chunkSize;
	}
	fclose(file);
	return sent;
}

int main()
{
	WSADATA wsaData;
	if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
		return 1;

	SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	sockaddr_in serverAddress{};
	serverAddress.sin_family = AF_INET;
	serverAddress.sin_addr.s_addr = inet_addr("192.168.0.5");
	serverAddress.sin_port = htons(23033);

	bool saved = false;
	if (serverSocket != INVALID_SOCKET)
	{
		if (connect(serverSocket, reinterpret_cast<sockaddr*>(&serverAddress), sizeof(serverAddress)) == 0)
		{
			char greeting[1024];
			int received = 0;
			while (received < sizeof(greeting) && recv(serverSocket, greeting + received, 1, 0) == 1)
			{
				if (greeting[received++] == '\0')
				{
					std::cout << "Recv Data " << greeting << '\n';
					char result;
					saved = SendImage(serverSocket)
						&& recv(serverSocket, &result, 1, 0) == 1 && result == 1;
					break;
				}
			}
		}
		closesocket(serverSocket);
	}
	WSACleanup();

	std::cout << (saved ? "Image.png saved on the server." : "Image transfer failed.") << '\n';
	return saved ? 0 : 1;
}
