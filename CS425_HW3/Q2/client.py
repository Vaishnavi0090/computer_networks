from socket import *

def start_client():
    server_ip = "127.0.0.1"
    server_port = 12000
    buffer_size = 2048

    # Create UDP socket
    client_socket = socket(AF_INET, SOCK_DGRAM)

    while True:
        try:
            message = input("Enter message (type 'exit' to quit): ")

            if message.lower() == "exit":
                break

            # Send message
            client_socket.sendto(message.encode(), (server_ip, server_port))

            # Receive response
            response, _ = client_socket.recvfrom(buffer_size)
            print("Reply from server:", response.decode(), "\n")

        except Exception as e:
            print("Error:", e)
            break

    client_socket.close()

if __name__ == "__main__":
    start_client()