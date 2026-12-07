#include "Server.h"
#include "Board.h"

Server::Server(std::shared_ptr<Board> _board) : board(_board)
{
}
Server::~Server()
{
}
sf::Packet Server::packData( std::string _string, sf::Vector2f _origin, sf::Vector2f _destination) const
{
	sf::Packet packet;
	packet << _string << _origin.x << _origin.y << _destination.x << _destination.y;
	return packet;
}
void Server::unpackData(sf::Packet _packet, std::string& _string, sf::Vector2f& _origin, sf::Vector2f& _destination)
{
	_packet >> _string >> _origin.x >> _origin.y >> _destination.x >> _destination.y;
}

void Server::init()
{
	if (listener == nullptr)
	{
		listener = std::make_unique<sf::TcpListener>();
	}
	if (listener->listen(53000) != sf::Socket::Status::Done)
	{
		std::cout << "Couldnt bind listener to port 53000" << std::endl;
	}
}

void Server::run()
{
	//std::thread input_thread([&] {input();});
	//input_thread.detach();

	std::thread run_thread([&] {
		while (running)
		{
			sf::TcpSocket& c_sock = *connections.emplace_back(std::make_unique<sf::TcpSocket>());

			if (listener->accept(c_sock) != sf::Socket::Status::Done)
			{
				connections.pop_back();
				std::cout << "Connection failed on server side" << std::endl;
				continue;
			}
			std::cout << "Client connected at" << c_sock.getRemotePort() << std::endl;

			workers.emplace_back([&] {
				listen(c_sock);
				std::cout << "Disconnect detected" << std::endl;
				std::lock_guard<std::mutex> lck(mutex);

				for (int i = 0; i < connections.size(); i++)
				{
					if (connections[i]->getRemotePort() == c_sock.getRemotePort())
					{
						connections.erase(std::next(connections.begin(), i));
						break;
					}
				}
				});
		}
		});
	run_thread.detach();
}

void Server::input()
{
	while (running)
	{
		std::string str;
		std::getline(std::cin, str);
		std::cin.clear();
		std::lock_guard<std::mutex>lck(mutex);
		for (std::unique_ptr<sf::TcpSocket>& connection : connections)
		{
			connection->send(reinterpret_cast<char*>(str.data()), str.length());
		}
	}
}

void Server::listen(sf::TcpSocket& c_socket)
{
	bool continue_receiving = true;

	//char data[1028];
	sf::Packet packet;
	std::size_t received;

	while (continue_receiving)
	{
		sf::Socket::Status status = c_socket.receive(packet);
		 //SOMEWHEWERRE HERREEEE!!!!!!
		if (status == sf::Socket::Status::Disconnected)
		{
			continue_receiving = false;
			std::cout << "Disconnected " << std::endl;
		}

		//if (received < 1028) { data[received] = '\0'; }	
		relay(packet, c_socket);

		
	
		std::lock_guard<std::mutex> lck(mutex);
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
			board->moveByCoords(origin, destination);
		}
		//std::cout << reinterpret_cast<char*>(data) << std::endl;
	}
	c_socket.disconnect();
}

void Server::relay(sf::Packet _packet, sf::TcpSocket& c_socket)
{
	//char* message = reinterpret_cast<char*>(buffer.data());

	std::string string;
	sf::Vector2f origin;
	sf::Vector2f destination;
	unpackData(_packet, string, origin, destination);

	std::lock_guard<std::mutex> lck(mutex);
	for (std::unique_ptr<sf::TcpSocket>& connection : connections)
	{

		if (connection->getRemotePort() != c_socket.getRemotePort())
		{
			sf::Packet new_packet = packData(string, origin, destination);
			connection->send(new_packet);
		}
	}
}
void Server::input(sf::Packet _packet)
{
	sf::Packet packet;
	packet = _packet;

	std::lock_guard<std::mutex>lck(mutex);
	for (std::unique_ptr<sf::TcpSocket>& connection : connections)
	{
		connection->send(packet);
	}
	
}