/*
==========================================================
CRC PROGRAM – ASSIGNMENT IMPLEMENTATION
==========================================================

(a) Generates a 10-bit message
(b) Uses P = 110101 to generate 15-bit frame
(c) Introduces ONE transmission error
(d) Applies CRC at receiver to accept/discard

HOW TO COMPILE:
g++ crc.cpp -o crc

HOW TO RUN:
./crc
==========================================================
*/

#include <iostream>
#include <vector>
using namespace std;

// Perform XOR division
vector<int> computeCRC(vector<int> data, vector<int> generator) {
    int genLen = generator.size();

    for (int i = 0; i <= data.size() - genLen; i++) {
        if (data[i] == 1) {
            for (int j = 0; j < genLen; j++) {
                data[i + j] ^= generator[j];
            }
        }
    }

    vector<int> remainder(genLen - 1);
    for (int i = 0; i < genLen - 1; i++) {
        remainder[i] = data[data.size() - genLen + 1 + i];
    }

    return remainder;
}

void printBits(const vector<int>& v) {
    for (int bit : v)
        cout << bit;
    cout << endl;
}

int main() {
    cout << "===== CRC TRANSMISSION PROCESS =====\n\n";
    // (a) 10-bit message
    vector<int> message = {1,0,1,0,0,1,1,0,1,1};
    cout << "Original 10-bit Message (k = 10): ";
    printBits(message);
    // (b) Generator P
    vector<int> generator = {1,1,0,1,0,1};
    cout << "CRC Generator P (6 bits): 110101\n";
    int r = generator.size() - 1;   // 5
    // Append zeros
    vector<int> paddedMessage = message;
    for (int i = 0; i < r; i++)
        paddedMessage.push_back(0);
    // Compute CRC
    vector<int> crc = computeCRC(paddedMessage, generator);
    cout << "Generated CRC bits (5 bits): ";
    printBits(crc);
    // Create transmitted frame
    vector<int> transmittedFrame = message;
    transmittedFrame.insert(transmittedFrame.end(), crc.begin(), crc.end());
    cout << "Transmitted Frame T (15 bits): ";
    printBits(transmittedFrame);
    // (c) Introduce ONE bit error
    vector<int> receivedFrame = transmittedFrame;
    receivedFrame[4] ^= 1;   // Flip 5th bit only
    cout << "\n--- Introducing 1-bit Error ---\n";
    cout << "Received Frame (with 1-bit error): ";
    printBits(receivedFrame);
    // (d) Apply CRC at receiver
    vector<int> remainder = computeCRC(receivedFrame, generator);
    cout << "CRC Remainder at Receiver: ";
    printBits(remainder);
    bool errorDetected = false;
    for (int bit : remainder) {
        if (bit != 0) {
            errorDetected = true;
            break;
        }
    }
    if (errorDetected)
        cout << "Result: Frame DISCARDED (Error Detected)\n";
    else
        cout << "Result: Frame ACCEPTED (No Error)\n";

    return 0;
}