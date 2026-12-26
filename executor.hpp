#ifndef EXECUTOR_HPP
#define EXECUTOR_HPP

#include <sys/socket.h> // socket, connect
#include <sys/un.h>     // sockaddr_un
#include <unistd.h>     // write, close
#include <stdio.h>
#include <string>
#include <iostream>
#include <linux/uinput.h>
#include <cinttypes>

#include "instructions/instructions_all.hpp"

inline void sendHeader(int fd, uint8_t type, uint8_t length) {
    instruction_header header;
    header.instruction_type = static_cast<std::byte>(type);
    header.instruction_length = static_cast<std::byte>(length);

    write(fd, &header, sizeof(header));
}

inline void sendInstruction(int fd, const uint8_t* instruction_data, uint8_t instruction_length) {
    if (!(instruction_length > 0)) {return;}
    write(fd, instruction_data, instruction_length);
}

///@return socket fd
inline int initialize(){
    struct sockaddr_un addr{};
    addr.sun_family = AF_UNIX;
    strcpy(addr.sun_path, "/tmp/vinput.sock"); //socket of the reciever

    int fd = socket(AF_UNIX, SOCK_STREAM, 0);
    int rs = connect(fd, (sockaddr*)&addr, sizeof(addr));
    if (rs == -1) {
        std::cerr << "Socket failed to create start the background process first before running this app\n"; // Yea in normal use should never trigger but add a cerr if hell happens it shows up something even if stupid
        std::exit(EXIT_FAILURE); // my guess is this would break Qt but for more info check comment above ^^^^^ if your IDE doesn't wrap it of course
    }
    return fd;
}

namespace Keyboard {
    inline void kbUP(int fd = -1, uint16_t key_code = KEY_0){
        if (fd == -1){ return;}
        INSTR_KEYBOARD::keyboard_key_up cmd;
        cmd.key_code = key_code;
        sendHeader(fd, 1, sizeof(cmd));
        sendInstruction(fd, reinterpret_cast<const uint8_t*>(&cmd), sizeof(cmd));
    }
    inline void kbDOWN(int fd = -1, uint16_t key_code = KEY_0){
        if (fd == -1){ return;}
        INSTR_KEYBOARD::keyboard_key_down cmd;
        cmd.key_code = key_code;
        sendHeader(fd, 1, sizeof(cmd));
        sendInstruction(fd, reinterpret_cast<const uint8_t*>(&cmd), sizeof(cmd));
    }
    inline void kbPRESS(int fd = -1, uint16_t key_code = KEY_0){
        if (fd == -1){ return;}
        INSTR_KEYBOARD::keyboard_key_press cmd;
        cmd.key_code = key_code;
        sendHeader(fd, 1, sizeof(cmd));
        sendInstruction(fd, reinterpret_cast<const uint8_t*>(&cmd), sizeof(cmd));
    }
}
namespace Mouse {

}
namespace Controller {

}


#endif