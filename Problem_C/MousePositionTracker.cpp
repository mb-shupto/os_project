#include <windows.h>  //for calling Win32 API functions like GetCursorPos and Sleep.

#include <stdio.h>  // For printf

int main() {
    POINT cursorPos;  //Uses a POINT structure to store x/y.
    printf("Monitoring mouse position (press Ctrl+C to exit)...\n");

    while (1) {  // Infinite loop to constantly monitor
        if (GetCursorPos(&cursorPos)) { //Prints the position in a loop.
            printf("Mouse Position: X = %ld, Y = %ld\n", cursorPos.x, cursorPos.y); //
        } else {
            printf("Error getting cursor position.\n");
        }
        Sleep(100);  // Update every 100ms to control rate; adjust as needed
    }

    return 0;
}