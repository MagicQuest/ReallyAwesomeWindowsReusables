# <u>R</u>eally<u>A</u>wesome<u>W</u>indows<u>R</u>eusables
**RAWR** is a useful library containing random things i seem to use a lot.

# Use
Add the include folder to your include directories and link with `ReallyAwesomeWindowsReusables.lib`

Currently there are three main components which all live in the `RAWR` namespace

* `#include "ReallyAwesomeWindowsReusables.h"` (Used to include all headers at once)
    * `#include "RAWR/AudioManager.h"`
        * Contains classes for playing audio with WASAPI.
    * `#include "RAWR/ConsoleColor.h"`
        * Contains a single class for setting and restoring the console text color once the `ConsoleColor` instance goes out of scope.
    * `#include "RAWR/Reader.h"`
        * Contains `Reader` subclasses that can read data from a stream or a file.
        
        * `Reader` uses a template so that the index field may be another type (namely a double for the `FloatingDataReader` class)

        * These pair nicely with le `AudioManager` for reading audio files.

# Examples
### RAWR/AudioManager.h
Lowkey this shit too complicated and at some point i'll probably link [a project I made](github.com/magicquest/WindowsAudioSamplingApplicationeryProgrammaticInterfacious2) using it (right now the link does not exist though lol i haven't published it yet)

### RAWR/ConsoleColor.h
```cpp
#include <iostream>
#include <windows.h>
#include "RAWR/ConsoleColor.h"

#pragma comment(lib, "ReallyAwesomeWindowsReusables.lib")

using RAWR::ConsoleColor;

int main() {
    printf("Hello World!\n");
    {
        ConsoleColor _(FOREGROUND_RED);
        printf("Oh noes!\n");
    }
    printf("Color restored :)\n");
    return 0;
}
```

### RAWR/Reader.h
```cpp
#include <iostream>
#include <vector>
#include <windows.h>
#include "RAWR/ConsoleColor.h"
#include "RAWR/Reader.h"

#pragma comment(lib, "ReallyAwesomeWindowsReusables.lib")

using namespace RAWR;

bool parseWav(DataReader& reader) {
    char fourcc[5];
    fourcc[4] = '\0';
    reader.next(fourcc, 4);

    if(strcmp(fourcc, "RIFF") != 0) {
        ConsoleColor _(FOREGROUND_RED);
        printf("RIFF header missing?\n");
        return false;
    }

    //continue reading...

    return true;
}

int main() {

    {
        //assume we've opened an audio file
        HANDLE hFile; /* = CreateFile(...);*/
        LARGE_INTEGER size; GetFileSizeEx(hFile, &size);

        //FileReader holds a weak reference to the underlying data
        //FileReader also inherits from DataReader!
        //you are responsible for closing the file!
        FileReader reader(hFile, 0, size.QuadPart, false);

        parseWav(reader);

        //...

        CloseHandle(hFile);
    }

    {
        //or... assume we've read an audio file into this vector and now we need to parse the header!
        std::vector<BYTE> audio = {'R','I','F','F', /*...*/};

        //DataReader holds a weak reference to the underlying data
        //you are responsible for freeing the memory given to any Reader class
        DataReader reader(audio.data(), audio.size(), false);

        parseWav(reader);

        //...
    }

    return 0;
}
```

:3c