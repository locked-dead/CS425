import socket

serverPort = 12000
serverSocket = socket.socket(socket.AF_INET, socket.SOCK_DGRAM) 
serverSocket.bind(('', serverPort))

print("The server is ready to receive requests...")

while True:
    message, clientAddress = serverSocket.recvfrom(2048) 
    print(f"Received message from client: {message.decode()}")
    
    modifiedMessage = message.decode().upper()
    serverSocket.sendto(modifiedMessage.encode(), clientAddress)