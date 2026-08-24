from socket import *

def start_server():
    server_port = 12000
    buffer_size = 2048

    # Create UDP socket
    server_socket = socket(AF_INET, SOCK_DGRAM)

    # Bind to localhost
    server_socket.bind(("127.0.0.1", server_port))
    print("UDP Server is running on port", server_port)

    while True:
        try:
            # Receive message
            message, client_addr = server_socket.recvfrom(buffer_size)

            decoded_msg = message.decode()
            print(f"[RECEIVED] From {client_addr}: {decoded_msg}")

            # Process (example: reverse + uppercase)
            response = decoded_msg[::-1].upper()

            # Send response
            server_socket.sendto(response.encode(), client_addr)
            print(f"[SENT] To {client_addr}: {response}\n")

        except KeyboardInterrupt:
            print("\nServer shutting down...")
            break

    server_socket.close()

if __name__ == "__main__":
    start_server()