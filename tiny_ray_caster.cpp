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

    
    vector<uint32_t> walltext; // textures for the walls
    size_t walltext_size;  // texture dimensions (it is a square)
    size_t walltext_cnt;   // number of different textures in the image
    std::vector<uint32_t> framebuffer(win_w*win_h, pack_color(255, 255, 255));
    if (!load_texture("./walltext.png", walltext, walltext_size, walltext_cnt)) {
        cerr << "Failed to load wall textures" << endl;
        return -1;
    }

    //

    assert(sizeof(map) == map_w*map_h+1); // +1 for the null terminated string

    float player_x =  INITIAL_PLAYER_X; // og  3.456;  player x position
    float player_y =  INITIAL_PLAYER_Y; // og 2.345;  player y position
    float player_a = INITIAL_PLAYER_A; // palyer's view direction
    
    const float fov = M_PI/3.; // field of view
    const size_t color_sections = 3;
    const size_t color_hues = 3;
    const size_t ncolors = color_hues * color_sections + 1; // +1 for grey (??)
  

    for (size_t j = 0; j<win_h; j++) { // fill the screen with color gradients
        for (size_t i = 0; i<win_w; i++) {
            uint8_t r = 225; // varies between 0 and 255 as j sweeps the vertical
            uint8_t g = 225; // varies between 0 and 255 as i sweeps the horizontal // maybe like don't 
            uint8_t b = 225;
            framebuffer[i+j*win_w] = pack_color(r, g, b);
        }
    }

    
    /*for (size_t frame=0; frame<360; frame++) {
        stringstream ss;
        ss << std::setfill('0') << std::setw(5)  << frame << ".ppm";
        player_a += 2*M_PI/360;

        framebuffer = std::vector<uint32_t>(win_w*win_h, pack_color(100, 100, 100)); // clear the screen

        for (size_t j=0; j<map_h; j++) { // draw the map
            for (size_t i=0; i<map_w; i++) {
                if (map[i+j*map_w]==' ') continue; // skip empty spaces
                size_t rect_x = i*rect_w;
                size_t rect_y = j*rect_h;
               size_t texid = map[i+j*map_w] - '0';
            	assert(texid<walltext_cnt);
            	draw_rectangle(framebuffer, win_w, win_h, rect_x, rect_y, rect_w, rect_h, walltext[texid*walltext_size]); // the color is taken from the upper left pixel of the texture #texid 
      */

    render_map(framebuffer, walltext, walltext_size, walltext_cnt); 


    draw_rectangle(framebuffer, win_w, win_h, player_x*rect_w, player_y*rect_h, 5, 5, pack_color(255, 255, 255));

	
	// main loop

   render_frame(framebuffer, walltext, walltext_size, walltext_cnt, player_x, player_y, player_a);  
   render_animation(framebuffer, walltext, walltext_size, walltext_cnt, player_x, player_y, player_a);
    // /mainloop

    drop_ppm_image("imgs/out.ppm", framebuffer, win_w, win_h);

    
    return 0;
}

// END
