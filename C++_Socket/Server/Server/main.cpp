#include <iostream>
#include <WinSock2.h>
#include <WS2tcpip.h>
#include <tchar.h>
#include <thread>
#include <vector>

using namespace std;

#pragma comment(lib, "ws2_32.lib")

bool Initialize()
{
	WSADATA data;
	return WSAStartup(MAKEWORD(2, 2), &data) == 0;
}

void InteractWithClient(SOCKET clientSocket, vector<SOCKET>&clients)
{
	// rend and recive the  , we should keep doing, 
	char buffer[4096];
	while (1)
	{

		int bytesrecvd = recv(clientSocket, buffer, sizeof(buffer), 0); // wait for client to send something
		if (bytesrecvd <= 0)
		{
			cout << "message from client disconnected: ....###########" << endl;
			break;
		}
		string message(buffer, bytesrecvd);
		cout << "Client says : " << message << endl;

		for (auto client : clients)
		{
			if (client != clientSocket)
			{
				send(client, message.c_str(), message.length(), 0); 
			}
		}
	}

	auto it = find(clients.begin(), clients.end(), clientSocket);
	if (it != clients.end())
	{
		clients.erase(it);
	}
	cout << "clinet connected" << endl;
	 
	closesocket(clientSocket);
}

int main()
{
	if (!Initialize())
	{
		cout << "Failed to initialize Winsock." << endl;
	}
	cout << "Hello, Server!" << endl;


	//so lets create our server;
	SOCKET listening = socket(AF_INET, SOCK_STREAM, 0);  //iv4, tcp, ip protocol(what kind of streaming let the sever decide)
	if(listening == INVALID_SOCKET)
	{
		cout << "Can't create a socket! Quitting" << endl;
		return -1;
	}

	// create a addess sturcture
	int port = 54000;
	sockaddr_in serveraddr; 
	serveraddr.sin_family = AF_INET; //ipv4
	serveraddr.sin_port = htons(port); //port number

	//convert the ipaddress (0.0.0.0) put inside the sin_family in binary format
	if (InetPton(AF_INET, _T("0.0.0.0"), &serveraddr.sin_addr) != 1)
	{
		cout<< "Can't convert ip address. Quitting" << endl;
		closesocket(listening);
		WSACleanup();
		return 1;
	}

	//bind the ip address and port to a socket
	if(bind(listening, reinterpret_cast<sockaddr*>(&serveraddr), sizeof(serveraddr)) == SOCKET_ERROR)
	{
		cout << "Can't bind the socket! Quitting" << endl;
		closesocket(listening);
		WSACleanup();
		return -1;
	}

	//listen on the socket
	if (listen(listening, SOMAXCONN) == SOCKET_ERROR)//SOMAXCONN is the max number of connections
	{
		cout << "Can't listen on the socket! Quitting" << endl;
		closesocket(listening);
		WSACleanup();
		return -1;

	}

	cout << "server is started listening on port : " << port <<endl;


	vector<SOCKET>clients;
	//accept a listening socket
	while (1)
	{
		SOCKET clinetSocket = accept(listening, nullptr, nullptr); //we dont care about the clients info
		if (clinetSocket == INVALID_SOCKET)
		{
			cout << "Can't accept a client! Quitting" << endl;
			closesocket(listening);
			WSACleanup();
			return -1;
		}

		//to like interactwith reacive and send and always like its  not end ,
		clients.push_back(clinetSocket);
		thread t1(InteractWithClient, clinetSocket, std::ref(clients));
		t1.detach();
	}

	
	closesocket(listening); 
	WSACleanup(); 
	return 0;
}
 