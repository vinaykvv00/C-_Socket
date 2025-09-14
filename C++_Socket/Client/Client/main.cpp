#include <iostream>
#include <WinSock2.h>
#include <WS2tcpip.h>
#include <tchar.h>
#include <string>
#include <thread>

using namespace std;

#pragma comment(lib, "ws2_32.lib")

/*
* initialize client program
* create a socket
* connect to server
* send and receive data
* close the socket		


*/

bool initClient() {
	WSADATA Data;
	int iResult;
	// Initialize Winsock
	iResult = WSAStartup(MAKEWORD(2, 2), &Data);
	if (iResult != 0) {
		cout << "WSAStartup failed: " << iResult << endl;
		return false;
	}
	return true;
}

void SendMsg(SOCKET s) {
	cout << "Enter your chat name:" << endl;
	string name, message;
	getline(cin, name);
	while (true) { 
		getline(cin, message);
		if (message == "exit") {
			break;
		}
		string msg = name + ": " + message;
		int bytesSent = send(s, msg.c_str(), msg.size() + 1, 0);
		if (bytesSent == SOCKET_ERROR) {
			cout << "Failed to send data to server" << endl;
			break;
		}
	}
	closesocket(s);
	WSACleanup();
}

void ReceiveMsg(SOCKET s) {
	char buffer[4096];
	int recvlength;
	string msg = "";
	while (true) {
		ZeroMemory(buffer, 4096);
		int bytesReceived = recv(s, buffer, 4096, 0);
		if (bytesReceived == SOCKET_ERROR) {
			cout << "Error in recv(). Quitting" << endl;
			break;
		}
		else
		{
			msg = string(buffer, 0, bytesReceived);
		}
		if (bytesReceived == 0) {
			cout << "Server disconnected" << endl;
			break;
		}
		cout << string(buffer, 0, bytesReceived) << endl;
	}
	closesocket(s);
	WSACleanup();
}


int main() {

	if(!initClient()) {
		cout << "Failed to initialize client" << endl;
		return -1;
	}

	// so we need a ip address and port of the server to connect to

	SOCKET s;
	
	

	s = socket(AF_INET, SOCK_STREAM, 0);

	if(s == INVALID_SOCKET) {
		cout << "Failed to create socket" << endl;
		WSACleanup();
		return -1;
	}

	int port = 54000;
	string severaddress = "127.1.1.0"; // localhost
	sockaddr_in serveraddr;
	serveraddr.sin_family = AF_INET;
	serveraddr.sin_port = htons(port);	
	inet_pton(AF_INET, severaddress.c_str(), &serveraddr.sin_addr);	

	if(connect(s, reinterpret_cast<sockaddr*>(&serveraddr), sizeof(serveraddr)) == SOCKET_ERROR)
	{

		cout << "Failed to connect to server" << endl;
		closesocket(s);
		WSACleanup();
		return -1; 
	}
	cout << "successfully connected to server" << endl;

	thread sendthread(SendMsg, s);
	thread receivethread(ReceiveMsg, s);

	sendthread.join();
	receivethread.join();

	return 0;
}