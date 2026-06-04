#pragma once
#include <Windows.h>
#include <Psapi.h>
#include <vector>
#include <string>

class MemoryUtils {
public:
    static uintptr_t FindPattern(const char* signature) {
        uintptr_t moduleBase = (uintptr_t)GetModuleHandleA(nullptr);
        MODULEINFO moduleInfo;
        GetModuleInformation(GetCurrentProcess(), (HMODULE)moduleBase, &moduleInfo, sizeof(moduleInfo));
        uintptr_t moduleSize = (uintptr_t)moduleInfo.SizeOfImage;

        std::vector<char> patternBytes;
        std::vector<char> maskBytes;
        
        // Parse the signature string (e.g., "48 8B 05 ? ? ? ?")
        std::string sigStr(signature);
        for (size_t i = 0; i < sigStr.length(); i++) {
            if (sigStr[i] == ' ') continue;
            if (sigStr[i] == '?') {
                patternBytes.push_back(0);
                maskBytes.push_back('?');
            } else {
                patternBytes.push_back((char)strtol(&sigStr[i], nullptr, 16));
                maskBytes.push_back('x');
                while (i < sigStr.length() && sigStr[i] != ' ') i++;
            }
        }

        size_t patternLength = patternBytes.size();
        for (uintptr_t i = 0; i < moduleSize - patternLength; i++) {
            bool found = true;
            for (size_t j = 0; j < patternLength; j++) {
                if (maskBytes[j] == 'x' && *(char*)(moduleBase + i + j) != patternBytes[j]) {
                    found = false;
                    break;
                }
            }
            if (found) {
                return moduleBase + i;
            }
        }
        return 0x0;
    }
};