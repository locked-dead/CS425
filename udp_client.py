import socket

serverName = '127.0.0.1'
serverPort = 12000

clientSocket = socket.socket(socket.AF_INET, socket.SOCK_DGRAM) 
message = input('Input a lowercase sentence to send to the server: ')

clientSocket.sendto(message.encode(), (serverName, serverPort)) 
modifiedMessage, serverAddress = clientSocket.recvfrom(2048) 

print(f"Reply from server: {modifiedMessage.decode()}")

clientSocket.close()