#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>
#include <cassert>


#define _USE_MATH_DEFINES
#include <cmath>

#include <sstream>
#include <iomanip>


#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "renderer.h"
#include "settings.h"

using namespace std;


// MAIN //


int main() {

    std::vector<uint32_t> framebuffer(win_w*win_h, pack_color(200, 200, 200));
   
 
    vector<uint32_t> walltext; // textures for the walls
    size_t walltext_size;  // texture dimensions (it is a square)
    size_t walltext_cnt;   // number of different textures in the image
    if (!load_texture("./walltext.png", walltext, walltext_size, walltext_cnt)) {
        cerr << "Failed to load wall textures" << endl;
        return -1;
    }

    //

    assert(sizeof(map) == map_w*map_h+1); // +1 for the null terminated string

    float player_x =  INITIAL_PLAYER_X; // og  3.456;  player x position
    float player_y =  INITIAL_PLAYER_Y; // og 2.345;  player y position
    float player_a = INITIAL_PLAYER_A; // palyer's view direction
    

	// main loop // evidently not a loop

   render_frame(framebuffer, walltext, walltext_size, walltext_cnt, player_x, player_y, player_a);  
   render_animation(framebuffer, walltext, walltext_size, walltext_cnt, player_x, player_y, player_a);
    // /mainloop

    drop_ppm_image("imgs/out.ppm", framebuffer, win_w, win_h);

    
    return 0;
}

// END
