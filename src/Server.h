#pragma once
	#include <SFML/Network.hpp>
	#include <thread>
	#include <vector>
	#include <iostream>
	#include <mutex>
	#include <memory>
	#include "Board.h"

class Server
{
public:
	Server(std::shared_ptr<Board> _board);
	~Server();
	void init();
	void run();
	void listen(sf::TcpSocket& c_socket);
	void send(std::string buffer, sf::TcpSocket& c_socket);
	void input();
	void relay(sf::Packet _packet, sf::TcpSocket& c_socket);
	void input(sf::Packet _packet);
	void unpackData(sf::Packet _packet, std::string& _string, sf::Vector2f& _origin, sf::Vector2f& _destination);
	sf::Packet packData(std::string _string = "", sf::Vector2f _origin = { -1,-1 }, sf::Vector2f _destination = { -1,-1 }) const;
private:
	std::vector<std::thread> workers;
	std::vector<std::unique_ptr<sf::TcpSocket>> connections;
	std::unique_ptr<sf::TcpListener> listener;
	std::shared_ptr<Board> board;
	bool running = true;
	std::mutex mutex;
	
	
};
