#include <ApplicationServices/ApplicationServices.h>
#include <iostream>

// Callback for key events
CGEventRef eventCallback(CGEventTapProxy proxy,
                         CGEventType type,
                         CGEventRef event,
                         void* refcon)
{
    if (type == kCGEventKeyDown) {
        int64_t keycode = CGEventGetIntegerValueField(event, kCGKeyboardEventKeycode);
        std::cout << "Key pressed: " << keycode << std::endl;
    }

    // Must return the original event so it continues through the system
    return event;
}

int main(int argc, char* argv[])
{
    // Create an event tap
    CGEventMask eventMask = CGEventMaskBit(kCGEventKeyDown);

    CFMachPortRef eventTap = CGEventTapCreate(
        kCGSessionEventTap,           // listens to all user session events
        kCGHeadInsertEventTap,        // highest priority
        kCGEventTapOptionDefault,     // active
        eventMask,
        eventCallback,
        nullptr
    );

    if (!eventTap) {
        std::cerr << "Failed to create event tap. "
                     "Check Accessibility permissions." << std::endl;
        return 1;
    }

    // Create a run loop source
    CFRunLoopSourceRef runLoopSource =
        CFMachPortCreateRunLoopSource(kCFAllocatorDefault, eventTap, 0);

    // Add to run loop
    CFRunLoopAddSource(CFRunLoopGetCurrent(), runLoopSource, kCFRunLoopCommonModes);

    // Enable the tap
    CGEventTapEnable(eventTap, true);

    // Start the run loop
    CFRunLoopRun();

    return 0;
}
