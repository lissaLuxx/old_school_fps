#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>
#include <cassert>
#include <cmath>
#include <sstream>
#include <iomanip>


#define _USE_MATH_DEFINES

using namespace std;

uint32_t pack_color(const uint8_t r, const uint8_t g, const uint8_t b, const uint8_t a=255) {
    return (a<<24) + (b<<16) + (g<<8) + r;
}

void unpack_color(const uint32_t &color, uint8_t &r, uint8_t &g, uint8_t &b, uint8_t &a) {
    r = (color >>  0) & 255;
    g = (color >>  8) & 255;
    b = (color >> 16) & 255;
    a = (color >> 24) & 255;
}



void drop_ppm_image(const std::string filename, const std::vector<uint32_t> &image, const size_t w, const size_t h) {
    assert(image.size() == w*h);
    std::ofstream ofs(filename);
    ofs << "P6\n" << w << " " << h << "\n255\n";
    for (size_t i = 0; i < h*w; ++i) {
        uint8_t r, g, b, a;
        unpack_color(image[i], r, g, b, a);
        ofs << static_cast<char>(r) << static_cast<char>(g) << static_cast<char>(b);
    }
    ofs.close();
}

void draw_rectangle(std::vector<uint32_t> &img, const size_t img_w, const size_t img_h, const size_t x, const size_t y, const size_t w, const size_t h, const uint32_t color) {
    assert(img.size()==img_w*img_h);
    for (size_t i=0; i<w; i++) {
        for (size_t j=0; j<h; j++) {
            size_t cx = x+i;
            size_t cy = y+j;
            if (cx >=img_w || cy >= img_h) continue;
            img[cx + cy*img_w] = color;
        }
    }
}


// MAIN //


int main() {
    const size_t win_w = 1024; // image width
    const size_t win_h = 512; // image height
    std::vector<uint32_t> framebuffer(win_w*win_h, 225); // the image itself, initialized to white (-ish)

    const size_t map_w = 16; // map width
    const size_t map_h = 16; // map height
    
    const char map[] = "9888888888888889"\
                       "1  6           2"\
                       "1  15 288885  22"\
                       "11    5    1  22"\
                       "1  5  285 15  22"\
                       "1  21 25       2"\
                       "1  25 277775   2"\
                       "1   8      5   2"\
                       "1 6 1   2      2"\
                       "1   8   2 6 3572"\
                       "1       2     52"\
                       "177775 584     2"\
                       "1         45   2"\
                       "1 2888885  45  2"\
                       "1   5          2"\
                       "9777777777777779"; // our game map
    assert(sizeof(map) == map_w*map_h+1); // +1 for the null terminated string

    float player_x =  6.8; // og  3.456;  player x position
    float player_y =  8.4; // og 2.345;  player y position
    float player_a = 1.523; // palyer's view direction
    
    const float fov = M_PI/3.; // field of view
    const size_t color_sections = 3;
    const size_t color_hues = 3;
    const size_t ncolors = color_hues * color_sections + 1; // +1 for grey (??)
  

    vector<uint32_t> colors(ncolors);
    for (size_t i=0; i<ncolors; i++) {

	if (i == 0) {
		colors[i] = pack_color(50, 50, 50);
	}	
	else if (i < color_hues){
		colors[i] = pack_color(50 + 20 * i, 20 + 5 * i, 20 * 10 * i);
	}

	else if (i < color_hues * 2){
		colors[i] = pack_color(30 + 5 * i, 20 + 15 * i, 50 * 5 * i);
	}

	else if (i < color_hues * 3) {
		colors[i] = pack_color(10 + 10 * i, 10 + 5 * i, 50 + 20 * i);
	}
	
    }


    for (size_t j = 0; j<win_h; j++) { // fill the screen with color gradients
        for (size_t i = 0; i<win_w; i++) {
            uint8_t r = 255*j/float(win_h); // varies between 0 and 255 as j sweeps the vertical
            uint8_t g = 255*i/float(win_w); // varies between 0 and 255 as i sweeps the horizontal
            uint8_t b = 0;
            framebuffer[i+j*win_w] = pack_color(r, g, b);
        }
    }

   const size_t rect_w = win_w/(map_w*2);
    const size_t rect_h = win_h/map_h;
    
    for (size_t frame=0; frame<360; frame++) {
        stringstream ss;
        ss << std::setfill('0') << std::setw(5)  << frame << ".ppm";
        player_a += 2*M_PI/360;

        framebuffer = std::vector<uint32_t>(win_w*win_h, pack_color(100, 100, 100)); // clear the screen

        for (size_t j=0; j<map_h; j++) { // draw the map
            for (size_t i=0; i<map_w; i++) {
                if (map[i+j*map_w]==' ') continue; // skip empty spaces
                size_t rect_x = i*rect_w;
                size_t rect_y = j*rect_h;
                size_t icolor = map[i+j*map_w] - '0';
                assert(icolor<ncolors);
                draw_rectangle(framebuffer, win_w, win_h, rect_x, rect_y, rect_w, rect_h, colors[icolor]);
            } 
	}
       


    draw_rectangle(framebuffer, win_w, win_h, player_x*rect_w, player_y*rect_h, 5, 5, pack_color(255, 255, 255));

	
	// main loop

    draw_rectangle(framebuffer, win_w, win_h, player_x*rect_w, player_y*rect_h, 5, 5, pack_color(255, 255, 255));


     for (size_t i=0; i<win_w; i++) { // draw the visibility cone
        float angle = player_a-fov/2 + fov*i/float(win_w/2);
            
	    for (float t=0; t<60; t+=.005) {
                float cx = player_x + t*cos(angle);
                float cy = player_y + t*sin(angle);
		size_t pix_x = cx*rect_w;
                size_t pix_y = cy*rect_h;
                framebuffer[pix_x + pix_y*win_w] = pack_color(160, 160, 160); // this draws the visibility cone
		

      		if (map[int(cx)+int(cy)*map_w]!=' ') { // our ray touches a wall, so draw the vertical column to create an illusion of 3D
      	
		size_t icolor = map[int(cx)+int(cy)*map_w] - '0';
        	assert(icolor<ncolors);
        	size_t column_height = win_h/(t*cos(angle-player_a));
        	draw_rectangle(framebuffer, win_w, win_h, win_w/2+i, win_h/2-column_height/2, 1, column_height, colors[icolor]);
        	break;
        
        	}	
       
      	   }
       }
    drop_ppm_image("imgs/frames/" + ss.str(), framebuffer, win_w, win_h);
	
    }
    // /mainloop

    
    return 0;
}

// END
