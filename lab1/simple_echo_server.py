import socket

s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
s.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)

s.bind(('0.0.0.0', 8080))
s.listen(1)
print("Server is running on port 8080...")

while True:
    conn, addr = s.accept()
    with conn:
        data = conn.recv(1024)
        if not data:
            break
        conn.sendall(data)