#include "Client.h"
#include "Server.h"

Client::Client(std::shared_ptr<Board> _board) : board(_board)
{
}

Client::~Client()
{
}

sf::Packet Client::packData(std::string _string, sf::Vector2f _origin, sf::Vector2f _destination) const
{
	sf::Packet packet;
	packet << _string << _origin.x << _origin.y << _destination.x << _destination.y;
	return packet;
}
void Client::unpackData(sf::Packet _packet, std::string& _string, sf::Vector2f& _origin, sf::Vector2f& _destination)
{
	_packet >> _string >> _origin.x >> _origin.y >> _destination.x >> _destination.y;
}

void Client::connect()
{
	if (socket == nullptr)
	{
		socket = std::make_unique < sf::TcpSocket>();
	}

	if (socket->connect(*sf::IpAddress::fromString("127.0.0.1"), 53000) == sf::Socket::Status::Done)
	{
		std::cout << "Youre connected!" << std::endl;
		connected = true;
	}
	else
	{
		std::cout << "failed to connect to 127.0.0.1::53000" << std::endl;
	}
}

void Client::input()
{
	
	while (running)
	{
		std::string str;
		std::getline(std::cin, str);
		std::cin.clear();

		if (connected)
		{
			socket->send(reinterpret_cast<char*>(str.data()), str.length());
		}
	}
}

void Client::run()
{
	running = true;
	std::thread input_thread([&] {input();});
	input_thread.detach();
	std::thread run_thread([&] {
		while (running)
		{
			char static_buffer[1028];
			while (connected)
			{
				std::size_t received;
				sf::Socket::Status status = socket->receive(static_buffer, 1028, received);

				if (status == sf::Socket::Status::Disconnected)
				{
					connected = false;
					std::cout << "Clean disconnected" << std::endl;
					socket->disconnect();
					break;
				}
				else
				{
					if (received < 1028) static_buffer[received] = '\0';
					std::cout << static_buffer << std::endl;

					sf::Packet packet;
					sf::Socket::Status status = socket->receive(packet);

					std::string string;
					sf::Vector2f origin;
					sf::Vector2f destination;
					unpackData(packet, string, origin, destination);
					if (string.length() > 0)
					{
						std::cout << string << std::endl;
					}
					if (origin.x >= 0 && destination.x >= 0)
					{
						std::lock_guard<std::mutex>; //lck(board_mutex);
						board->moveByCoords(origin, destination);
					}
					//std::string str;
					//std::getline(std::cin, str);
					//std::cin.clear();
					//sf::Packet packet = packData(str);
					//if (connected)
					//{
					//	socket->send(packet);
					//}


				}
			}
		}
		});
	run_thread.detach();
}

void Client::input(sf::Packet _packet)
{
	sf::Packet packet;
	packet = _packet;

	if (connected)
	{
		socket->send(packet);
	}
}