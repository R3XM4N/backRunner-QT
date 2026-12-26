#ifndef PARSER_HPP
#define PARSER_HPP

#include <string>
#include <sstream>
#include <cctype>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <linux/uinput.h>
#include <thread>
#include <chrono>
#include <atomic>

#include "executor.hpp"

/// LLM GENERATED char 2 uinput keys this is not a important project i ain't spending time doing all ofthose
inline uint16_t char2key(std::string key_text) {
    static const std::unordered_map<std::string, uint16_t> keys = {
        // Letters
        {"a", KEY_A}, {"b", KEY_B}, {"c", KEY_C}, {"d", KEY_D}, {"e", KEY_E},
        {"f", KEY_F}, {"g", KEY_G}, {"h", KEY_H}, {"i", KEY_I}, {"j", KEY_J},
        {"k", KEY_K}, {"l", KEY_L}, {"m", KEY_M}, {"n", KEY_N}, {"o", KEY_O},
        {"p", KEY_P}, {"q", KEY_Q}, {"r", KEY_R}, {"s", KEY_S}, {"t", KEY_T},
        {"u", KEY_U}, {"v", KEY_V}, {"w", KEY_W}, {"x", KEY_X}, {"y", KEY_Y},
        {"z", KEY_Z},

        // Digits and their shifted symbols
        {"1", KEY_1}, {"2", KEY_2}, {"3", KEY_3}, {"4", KEY_4}, {"5", KEY_5},
        {"6", KEY_6}, {"7", KEY_7}, {"8", KEY_8}, {"9", KEY_9}, {"0", KEY_0},
        {"!", KEY_1}, {"@", KEY_2}, {"#", KEY_3}, {"$", KEY_4}, {"%", KEY_5},
        {"^", KEY_6}, {"&", KEY_7}, {"*", KEY_8}, {"(", KEY_9}, {")", KEY_0},

        // Punctuation
        {"-", KEY_MINUS}, {"_", KEY_MINUS}, {"minus", KEY_MINUS},
        {"=", KEY_EQUAL}, {"+", KEY_EQUAL}, {"equal", KEY_EQUAL},
        {"[", KEY_LEFTBRACE}, {"{", KEY_LEFTBRACE}, {"leftbrace", KEY_LEFTBRACE},
        {"]", KEY_RIGHTBRACE}, {"}", KEY_RIGHTBRACE}, {"rightbrace", KEY_RIGHTBRACE},
        {";", KEY_SEMICOLON}, {":", KEY_SEMICOLON}, {"semicolon", KEY_SEMICOLON},
        {"'", KEY_APOSTROPHE}, {"\"", KEY_APOSTROPHE}, {"apostrophe", KEY_APOSTROPHE},
        {"`", KEY_GRAVE}, {"~", KEY_GRAVE}, {"grave", KEY_GRAVE},
        {"\\", KEY_BACKSLASH}, {"|", KEY_BACKSLASH}, {"backslash", KEY_BACKSLASH},
        {",", KEY_COMMA}, {"<", KEY_COMMA}, {"comma", KEY_COMMA},
        {".", KEY_DOT}, {">", KEY_DOT}, {"dot", KEY_DOT}, {"period", KEY_DOT},
        {"/", KEY_SLASH}, {"?", KEY_SLASH}, {"slash", KEY_SLASH},
        {"102nd", KEY_102ND},

        // Whitespace and editing
        {" ", KEY_SPACE}, {"space", KEY_SPACE},
        {"\n", KEY_ENTER}, {"enter", KEY_ENTER}, {"return", KEY_ENTER},
        {"\t", KEY_TAB}, {"tab", KEY_TAB},
        {"\b", KEY_BACKSPACE}, {"backspace", KEY_BACKSPACE},
        {"esc", KEY_ESC}, {"escape", KEY_ESC},
        {"delete", KEY_DELETE}, {"del", KEY_DELETE},
        {"insert", KEY_INSERT}, {"ins", KEY_INSERT},

        // Navigation
        {"up", KEY_UP}, {"down", KEY_DOWN}, {"left", KEY_LEFT}, {"right", KEY_RIGHT},
        {"home", KEY_HOME}, {"end", KEY_END},
        {"pageup", KEY_PAGEUP}, {"pgup", KEY_PAGEUP},
        {"pagedown", KEY_PAGEDOWN}, {"pgdn", KEY_PAGEDOWN},

        // Modifiers
        {"shift", KEY_LEFTSHIFT}, {"leftshift", KEY_LEFTSHIFT}, {"rightshift", KEY_RIGHTSHIFT},
        {"ctrl", KEY_LEFTCTRL}, {"control", KEY_LEFTCTRL},
        {"leftctrl", KEY_LEFTCTRL}, {"rightctrl", KEY_RIGHTCTRL},
        {"alt", KEY_LEFTALT}, {"leftalt", KEY_LEFTALT},
        {"rightalt", KEY_RIGHTALT}, {"altgr", KEY_RIGHTALT},
        {"meta", KEY_LEFTMETA}, {"super", KEY_LEFTMETA}, {"win", KEY_LEFTMETA},
        {"leftmeta", KEY_LEFTMETA}, {"rightmeta", KEY_RIGHTMETA},
        {"compose", KEY_COMPOSE}, {"menu", KEY_COMPOSE},

        // Locks and system
        {"capslock", KEY_CAPSLOCK}, {"numlock", KEY_NUMLOCK},
        {"scrolllock", KEY_SCROLLLOCK},
        {"sysrq", KEY_SYSRQ}, {"printscreen", KEY_SYSRQ},
        {"pause", KEY_PAUSE},

        // Function keys
        {"f1", KEY_F1}, {"f2", KEY_F2}, {"f3", KEY_F3}, {"f4", KEY_F4},
        {"f5", KEY_F5}, {"f6", KEY_F6}, {"f7", KEY_F7}, {"f8", KEY_F8},
        {"f9", KEY_F9}, {"f10", KEY_F10}, {"f11", KEY_F11}, {"f12", KEY_F12},
        {"f13", KEY_F13}, {"f14", KEY_F14}, {"f15", KEY_F15}, {"f16", KEY_F16},
        {"f17", KEY_F17}, {"f18", KEY_F18}, {"f19", KEY_F19}, {"f20", KEY_F20},
        {"f21", KEY_F21}, {"f22", KEY_F22}, {"f23", KEY_F23}, {"f24", KEY_F24},

        // Keypad
        {"kp0", KEY_KP0}, {"kp1", KEY_KP1}, {"kp2", KEY_KP2}, {"kp3", KEY_KP3},
        {"kp4", KEY_KP4}, {"kp5", KEY_KP5}, {"kp6", KEY_KP6}, {"kp7", KEY_KP7},
        {"kp8", KEY_KP8}, {"kp9", KEY_KP9},
        {"kpdot", KEY_KPDOT}, {"kpenter", KEY_KPENTER}, {"kpplus", KEY_KPPLUS},
        {"kpminus", KEY_KPMINUS}, {"kpasterisk", KEY_KPASTERISK},
        {"kpslash", KEY_KPSLASH}, {"kpequal", KEY_KPEQUAL}, {"kpcomma", KEY_KPCOMMA},

        // Media
        {"mute", KEY_MUTE}, {"volumeup", KEY_VOLUMEUP}, {"volumedown", KEY_VOLUMEDOWN},
        {"playpause", KEY_PLAYPAUSE}, {"stopcd", KEY_STOPCD},
        {"nextsong", KEY_NEXTSONG}, {"previoussong", KEY_PREVIOUSSONG},
        {"brightnessup", KEY_BRIGHTNESSUP}, {"brightnessdown", KEY_BRIGHTNESSDOWN},
    };

    for (char& c : key_text) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    if (key_text.size() > 4 && key_text.compare(0, 4, "key_") == 0) {
        key_text.erase(0, 4);
    }

    const auto it = keys.find(key_text);
    return it != keys.end() ? it->second : KEY_RESERVED;
}

inline void kill_server(int fd){
    sendHeader(fd, 0, 0);
}

inline void parse_macro(const std::string text, const int fd, std::atomic<bool> &run_flag, std::atomic<int> &return_value, std::atomic<bool> &loop_flag){
    std::istringstream in(text);
    std::string cmd;
    int line = 0;
    bool fail_flag = 0;
    bool run_state = 1;
    while (run_state) {
        while (in >> cmd){
            std::cout << "cmd " << cmd << "\n";  
            line++;
            if (cmd == "press") {
                std::string key_code;
                if (in >> key_code) {
                    Keyboard::kbPRESS(fd, char2key(key_code));
                    std::cout << "press valid " << key_code << "\n";  
                }
                else {
                    std::cout << "instruction fail " << key_code << "\n";  
                    fail_flag = 1;
                    break;
                }
            }
            else if (cmd == "up") {
                std::string key_code;
                if (in >> key_code) {
                    Keyboard::kbUP(fd, char2key(key_code));
                }
                else {
                    std::cout << "instruction fail " << key_code << "\n";  
                    fail_flag = 1;
                    break;
                }
            }
            else if (cmd == "down") {
                std::string key_code;
                if (in >> key_code) {
                    Keyboard::kbDOWN(fd, char2key(key_code));
                }
                else {
                    std::cout << "instruction fail " << key_code << "\n";  
                    fail_flag = 1;
                    break;
                }
            }
            else if (cmd == "wait") {
                int time;
                if (in >> time) {
                    std::this_thread::sleep_for(std::chrono::milliseconds(time));    
                }
                else {
                    break;
                }
            }
            else {
                fail_flag = 1;
                break;
            }
        }
        if (fail_flag) {
            std::cout << "Error at parsing. cmd was " << cmd <<"\n";
            return_value.store(line);
            run_state = 0;
            run_flag.store(0);
            return;
            /// STOP RETURN ERROR
        }
        else {
            return_value.store(0);
            /// CONTINUE SAVE 0
        }
        if (loop_flag.load()) { 
            in.clear();
            in.seekg(0);
            /// IF LOOPING CONTINUE
            continue;
        } 
        else {
            run_state = 0;
            run_flag.store(0);
            /// IF NOT LOOPING END THE LOOP
        }
    }
    return;
}

#endif