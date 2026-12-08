
import socket

def decode_hamming(code):
    b = [0] + [int(x) for x in code]

    # Calculate syndrome
    s1 = b[1] ^ b[3] ^ b[5] ^ b[7]
    s2 = b[2] ^ b[3] ^ b[6] ^ b[7]
    s4 = b[4] ^ b[5] ^ b[6] ^ b[7]

    error_position = s1 + (s2 * 2) + (s4 * 4)

    # Detect and correct error
    if error_position != 0:
        print("Error detected at position:", error_position)
        b[error_position] ^= 1
        print("Error corrected!")

    # Extract data bits
    return str(b[3]) + str(b[5]) + str(b[6]) + str(b[7])


# Create TCP server
server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

server.bind(("127.0.0.1", 5006))
server.listen(1)

print("Receiver waiting for sender...")

conn, addr = server.accept()
print("Connected to sender:", addr)

data = b""

while True:
    chunk = conn.recv(4096)

    if not chunk:
        break

    data += chunk

# Convert received data into codewords
encoded = data.decode().strip().split()

decoded_bits = ""

print("\nReceived Hamming Code:")

for code in encoded:
    print(code)
    decoded_bits += decode_hamming(code)

# Convert 8-bit binary into ASCII characters
message = ""

for i in range(0, len(decoded_bits), 8):
    byte = decoded_bits[i:i+8]

    if len(byte) == 8:
        message += chr(int(byte, 2))

print("\nOriginal Message:", message)

conn.close()
server.close()

print("Connection closed.")
