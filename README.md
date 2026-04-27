# P2P Chat Application

Peer-to-peer chat, built in C, for the Computer Networks discipline.

The main features of it are:
- Constant monitoring of incoming packages at the pre-defined port.
- Instantly shows the messages right after their arrival.
- Allows messages sending.
- Store the received messages in a chat with the respective profile.
- Allows messages forwarding, keeping the original sender name.

## Technologies used

* C Language: Core logic and memory management.
* UDP Sockets (`SOCK_DGRAM`): Connectionless and low-latency communication.
* Pthreads: Used to handle asynchronous networking. A background thread was implemented to listen to incoming packets and show the message in it, right after its arrival, keeping the interface responsive 
to user inputs.

## How to compile the project on Linux/WSL

Use the 'gcc' compiler and link the pthread library.

`gcc main.c functions.c -lpthread -o p2p-chat`

## Running on multiple instances

In order to test the peer-to-peer functionality, follow these steps:

1. Open 2 terminal tabs.
2. Launch the app in each tab: ` ./p2p-chat`
3. Choose different profiles to be loaded in each one: A, B or C.
4. Send some messagens, forward others and take a look at the separate message history.
