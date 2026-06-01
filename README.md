This program supports two operating modes:
0 → Receiver (RX) Mode
1 → Transmitter (TX) Mode

Before running the program, set the desired mode by modifying the configuration variable in the source code.

Receiver (RX) Mode
When the mode is set to 0, the device operates as a receiver. It continuously listens for incoming packets from the transmitter and processes the received data.

Transmitter (TX) Mode
When the mode is set to 1, the device operates as a transmitter. It sends packets to the receiver through the configured communication channel.

Communication Testing
This implementation demonstrates communication between the transmitter (TX) and receiver (RX) under two different scenarios:

1. Communication Without ChaCha Encryption
In this mode, messages are transmitted in plaintext. The receiver can directly read and process the incoming data without any decryption process. This scenario is used as a baseline to evaluate the normal communication performance between TX and RX.

2. Communication With ChaCha Encryption
In this mode, transmitted messages are encrypted using the ChaCha algorithm before being sent. Upon reception, the receiver decrypts the ciphertext using the same key and nonce configuration to recover the original message. This scenario demonstrates how secure communication can be established while maintaining successful data exchange between TX and RX devices.

Purpose of the Experiment
The objective of this implementation is to compare communication behavior between encrypted and unencrypted transmissions, as well as to verify that both TX and RX devices can successfully exchange data under both conditions.
