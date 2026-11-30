#pragma once

#define _CRT_SECURE_NO_WARNINGS
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <WinSock2.h>

#pragma comment(lib, "ws2_32.lib")

#define MOVE			1
#define SPAWN			2
#define DESTROY			3

struct PacketHeader
{
	unsigned short Length;
	unsigned short Code;
};

struct Packet : public PacketHeader
{
	char Data[1 << 16] = { 0, };

	void SetLength(int NewLength)
	{
		Length = NewLength;
		Length = htons(Length); // byteorder 변경
	}
};

// 4Byte  = Char Data[4] --> PacketHeader 에 들어갈 수 있음!!
struct MovePacket
{
	unsigned short X;
	unsigned short Y;

	void SetPacket(unsigned short InX, unsigned short InY)
	{
		X = InX;
		Y = InY;
		X = htons(X);
		Y = htons(Y);
	}
};
