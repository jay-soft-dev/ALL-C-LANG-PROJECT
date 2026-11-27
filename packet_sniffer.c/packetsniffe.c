#include <stdio.h>
#include <string.h>

// Defining a structure to hold network packet data
struct Packet {
    int packet_id;
    char source_ip[20];
    char destination_ip[20];
    char protocol[10];
    char payload_data[50];
};

// Function to analyze individual network packets for vulnerabilities
void analyze_packet(struct Packet p) {
    printf("\n");
    printf("ANALYZING PACKET ID: %d\n", p.packet_id);
    printf("SRC IP: %s | DST IP: %s\n", p.source_ip, p.destination_ip);
    printf("PROTOCOL DETECTED: %s\n", p.protocol);
    printf("PAYLOAD DATA: %s\n", p.payload_data);

    // Cyber Security Check for unencrypted protocols
    if (strcmp(p.protocol, "HTTP") == 0 || strcmp(p.protocol, "FTP") == 0) {
        printf(" SECURITY WARNING: UNENCRYPTED TRAFFIC DETECTED!\n");
        printf("CRITICAL: DATA IS IN PLAIN TEXT AND VULNERABLE TO SNIFFING.\n");
        
    } else if (strcmp(p.protocol, "HTTPS") == 0) {
        printf(" SECURE PACKET: TRAFFIC IS ENCRYPTED SAFELY.\n");
    } else {
        printf("INFO: STANDARD NETWORK TRAFFIC.\n");
    }
    printf("\n");
}

int main() {
    // Array of structures to store multiple network packets
    struct Packet network_traffic[3];
    printf("CYBER NETWORK PACKET SNIFFER\n");

    // Creating sample packet 1 (Vulnerable HTTP Data)
    network_traffic[0].packet_id = 1;
    strcpy(network_traffic[0].source_ip, "199.159.1.9");
    strcpy(network_traffic[0].destination_ip, "10.0.0.1");
    strcpy(network_traffic[0].protocol, "HTTP");
    strcpy(network_traffic[0].payload_data, "user=jay_pawar&pass=admin123");

    // Creating sample packet 2 (Secure HTTPS Data)
    network_traffic[1].packet_id = 2;
    strcpy(network_traffic[1].source_ip, "192.168.1.5");
    strcpy(network_traffic[1].destination_ip, "142.250.190.46");
    strcpy(network_traffic[1].protocol, "HTTPS");
    strcpy(network_traffic[1].payload_data, "xyz=encrypted_data_here");

    // Creating sample packet 3 (Vulnerable FTP Data)
    network_traffic[2].packet_id = 3;
    strcpy(network_traffic[2].source_ip, "172.16.254.1");
    strcpy(network_traffic[2].destination_ip, "10.0.0.5");
    strcpy(network_traffic[2].protocol, "FTP");
    strcpy(network_traffic[2].payload_data, "STOR secret_file.txt");

    // Loop through all captured packets and analyze them using function
    for (int i = 0; i < 3; i++) {
        analyze_packet(network_traffic[i]);
    }

    return 0;
}