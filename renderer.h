#ifndef RENDERER


#define RENDERER
#include "settings.h"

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


vector<uint32_t> texture_column(const std::vector<uint32_t> &img, const size_t texsize, const size_t ntextures, const size_t texid, const size_t texcoord, const size_t column_height) {
    const size_t img_w = texsize*ntextures;
    const size_t img_h = texsize;
    assert(img.size()==img_w*img_h && texcoord<texsize && texid<ntextures);
    std::vector<uint32_t> column(column_height);
    for (size_t y=0; y<column_height; y++) {
        size_t pix_x = texid*texsize + texcoord;
        size_t pix_y = (y*texsize)/column_height;
        column[y] = img[pix_x + pix_y*img_w];
    }
    return column;
}

//file handlers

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

bool load_texture(const std::string filename, std::vector<uint32_t> &texture, size_t &text_size, size_t &text_cnt) {
    int nchannels = -1, w, h;
    unsigned char *pixmap = stbi_load(filename.c_str(), &w, &h, &nchannels, 0);
    if (!pixmap) {
        std::cerr << "Error: can not load the textures" << std::endl;
        return false;
    }

    if (4!=nchannels) {
        std::cerr << "Error: the texture must be a 32 bit image" << std::endl;
        stbi_image_free(pixmap);
        return false;
    }

    text_cnt = w/h;
    text_size = w/text_cnt;
    if (w!=h*int(text_cnt)) {
        std::cerr << "Error: the texture file must contain N square textures packed horizontally" << std::endl;
        stbi_image_free(pixmap);
        return false;
    }

    texture = std::vector<uint32_t>(w*h);
    for (int j=0; j<h; j++) {
        for (int i=0; i<w; i++) {
            uint8_t r = pixmap[(i+j*w)*4+0];
            uint8_t g = pixmap[(i+j*w)*4+1];
            uint8_t b = pixmap[(i+j*w)*4+2];
            uint8_t a = pixmap[(i+j*w)*4+3];
            texture[i+j*w] = pack_color(r, g, b, a);
        }
    }
    stbi_image_free(pixmap);
    return true;
}

//
// render functions


void render_player(vector<uint32_t> &framebuffer, float player_x, float player_y){

	draw_rectangle(framebuffer, win_w, win_h, player_x*rect_w, player_y*rect_h, 5, 5, pack_color(PLAYER_COLOR));	    

}

void render_map_blank(vector<uint32_t> &framebuffer){

	framebuffer = vector<uint32_t> (win_h * win_w, pack_color(GREY_RGB));

}

void render_map(vector<uint32_t> &framebuffer, vector<uint32_t> &walltext, size_t walltext_size, size_t walltext_cnt){

for (size_t j=0; j<map_h; j++) { // draw the map
        for (size_t i=0; i<map_w; i++) {
            if (map[i+j*map_w]==' ') continue; // skip empty spaces
            size_t rect_x = i*rect_w;
            size_t rect_y = j*rect_h;
	    size_t texid = map[i+j*map_w] - '0';

            assert(texid<walltext_cnt);
            draw_rectangle(framebuffer, win_w, win_h, rect_x, rect_y, rect_w, rect_h, walltext[texid*walltext_size]); // the color is taken from the upper left pixel of the texture #texid

	} 
     }

}

void render_frame(vector<uint32_t> &framebuffer, vector<uint32_t> &walltext, size_t walltext_size, size_t walltext_cnt, float player_x, float player_y, float player_a){


     for (size_t i=0; i<win_w/2; i++) { // draw the visibility cone AND the "3D" view
        float angle = player_a-fov/2 + fov*i/float(win_w/2);
        for (float t=0; t<60; t+=.01) {
            float cx = player_x + t*cos(angle);
            float cy = player_y + t*sin(angle);

            int pix_x = cx*rect_w;
            int pix_y = cy*rect_h;

            framebuffer[pix_x + pix_y*win_w] = pack_color(160, 160, 160); // this draws the visibility cone
	    render_player(framebuffer, player_x, player_y);		

            if (map[int(cx)+int(cy)*map_w]!=' ') { // our ray touches a wall, so draw the vertical column to create an illusion of 3D
                size_t texid = map[int(cx)+int(cy)*map_w] - '0';
                assert(texid<walltext_cnt);
		size_t column_height = win_h/(t*cos(angle-player_a));
                
		//draw_rectangle(framebuffer, win_w, win_h, win_w/2+i, win_h/2-column_height/2, 1, column_height, walltext[texid*walltext_size]);
               
		float hitx = cx - floor(cx+.5); // hitx and hity contain (signed) fractional parts of cx and cy,
                float hity = cy - floor(cy+.5); // they vary between -0.5 and +0.5, and one of them is supposed to be very close to 0
                int x_texcoord = hitx*walltext_size;
                if (std::abs(hity)>std::abs(hitx)) { // we need to determine whether we hit a "vertical" or a "horizontal" wall (w.r.t the map)
                    x_texcoord = hity*walltext_size;
                }
                if (x_texcoord<0) x_texcoord += walltext_size; // do not forget x_texcoord can be negative, fix that
                assert(x_texcoord>=0 && x_texcoord<(int)walltext_size);

                std::vector<uint32_t> column = texture_column(walltext, walltext_size, walltext_cnt, texid, x_texcoord, column_height);
                pix_x = win_w/2+i;
                for (size_t j=0; j<column_height; j++) {
                    pix_y = j + win_h/2-column_height/2;
                    if (pix_y<0 || pix_y>=(int)win_h) continue;
                    framebuffer[pix_x + pix_y*win_w] = column[j];
                }

		
		break;
	      }
    	}
     }

}

void render_animation(vector<uint32_t> &framebuffer, vector<uint32_t> &walltext, size_t walltext_size, size_t walltext_cnt, float player_x, float player_y, float player_a){
	    for (size_t frame=0; frame<360; frame++) {
        std::stringstream ss;
        ss << std::setfill('0') << std::setw(5) << frame << ".ppm";
        player_a += 2*M_PI/360;
	
        render_map_blank(framebuffer);
	render_map(framebuffer, walltext, walltext_size, walltext_cnt);	
        render_frame(framebuffer, walltext, walltext_size, walltext_cnt, player_x, player_y, player_a);
        drop_ppm_image("imgs/frames/frame" + ss.str(), framebuffer, win_w, win_h);
    }
}

#endif

