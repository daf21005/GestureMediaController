//
//  MediaController.mm
//  GestureMediaController
//
//  Created by David Flores on 11/24/26.
//


#include "MediaController.hpp"
#include <cstdio>

#import <AppKit/AppKit.h>
#import <IOKit/hidsystem/ev_keymap.h>

namespace {
int keyCodeFor(MediaKey key) {
    switch (key) {
        case MediaKey::PlayPause:
            return NX_KEYTYPE_PLAY;
        case MediaKey::NextTrack:
            return NX_KEYTYPE_NEXT;
        case MediaKey::PreviousTrack:
            return NX_KEYTYPE_PREVIOUS;
        case MediaKey::VolumeUp:
            return NX_KEYTYPE_SOUND_UP;
        case MediaKey::VolumeDown:
            return NX_KEYTYPE_SOUND_DOWN;
        default:
            break;
    }
    return NX_KEYTYPE_PLAY;
}

void postKeyEvent(int keyCode, bool down) {
    // 0xA = key down, 0xB = key up
    int state = down ? 0xA : 0xB;
    
    NSEvent *event = [NSEvent otherEventWithType:NSEventTypeSystemDefined
                                        location:NSZeroPoint
                                   modifierFlags:(state << 8)
                                       timestamp:0
                                    windowNumber:0
                                         context:nil
                                         subtype:8
                                           data1:((keyCode << 16) | (state << 8))
                                           data2:-1];
    
    CGEventPost(kCGHIDEventTap, [event CGEvent]);
}

}

void sendMediaKey(MediaKey key) {
    if (!CGPreflightPostEventAccess()) {
        fprintf(stderr, "No permission to post events\n");
        CGRequestPostEventAccess();
        return;
    }
    
    int code = keyCodeFor(key);
    
    // press
    postKeyEvent(code, true);
    // release
    postKeyEvent(code, false);
}
