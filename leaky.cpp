#include <iostream>
using namespace std;

int main() {
    int bucket_size, output_rate, packet_size, stored = 0;
    int time = 0, i, incoming_packets, wait_time;

    cout << "Enter bucket size: ";
    cin >> bucket_size;

    cout << "Enter output rate: ";
    cin >> output_rate;

    cout << "Enter number of incoming packets: ";
    cin >> incoming_packets;

    for (i = 0; i < incoming_packets; i++) {
        cout << "\n--------------------------------------------------\n";
        cout << "Packet " << i + 1 << ": Incoming packet size at time " << time << ": ";
        cin >> packet_size;

        if (packet_size + stored > bucket_size) {
            int accepted = bucket_size - stored;
            if (accepted > 0) {
                stored += accepted;
                cout << "Bucket Overflow! Only " << accepted 
                     << " bytes accepted, " << (packet_size - accepted) 
                     << " bytes discarded.\n";
            } else {
                cout << "Bucket Overflow! Entire packet of " 
                     << packet_size << " bytes discarded.\n";
            }
        } else {
            stored += packet_size;
            cout << "Packet accepted. Current stored data: " 
                 << stored << " bytes\n";
        }

        // Transmit data for next few seconds until stored becomes zero
        wait_time = 0;
        while (stored > 0 && wait_time < 5) {
            int transmit = (stored >= output_rate) ? output_rate : stored;
            stored -= transmit;
            cout << "Time " << (time + 1 + wait_time) 
                 << " -------- Transmitted " << transmit 
                 << " bytes | Remaining = " << stored << " bytes\n";
            wait_time++;
        }

        time += wait_time;
    }

    // If there's still data left in buffer after all packets processed
    while (stored > 0) {
        int transmit = (stored >= output_rate) ? output_rate : stored;
        stored -= transmit;
        cout << "Time " << (++time) 
             << " -------- Transmitted " << transmit 
             << " bytes | Remaining = " << stored << " bytes\n";
    }

    cout << "--------------------------------------------------\n";
    cout << "All packets processed and bucket is now empty.\n";

    return 0;
}
