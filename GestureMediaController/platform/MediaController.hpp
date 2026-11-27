//
//  MediaController.hpp
//  GestureMediaController
//
//  Created by David Flores on 11/24/26.
//

#ifndef MediaController_hpp
#define MediaController_hpp


enum class MediaKey { PlayPause, NextTrack, PreviousTrack, VolumeUp, VolumeDown };

void sendMediaKey(MediaKey key);

#endif /* MediaController_hpp */
