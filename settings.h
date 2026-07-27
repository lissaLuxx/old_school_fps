#ifndef SETTINGS
#define SETTINGS
#define INITIAL_PLAYER_X 6.8
#define INITIAL_PLAYER_Y 8.4
#define INITIAL_PLAYER_A 1.523
#define GREY_RGB 130, 130, 130
#define PLAYER_COLOR 255, 255, 255

// consts
extern const size_t win_w = 1024; // image width
extern const size_t win_h = 512; // image height

extern const size_t map_w = 16; // map width
extern const size_t map_h = 16; // map height
extern const char map[] = "4411112222111144"\
                  	  "4              4"\
             	          "1              1"\
                  	  "2              3"\
                 	  "1              1"\
                 	  "1              1"\
                	  "1              1"\
                	  "1              1"\
                	  "1              1"\
               		  "1              1"\
                   	  "1              1"\
                   	  "1              1"\
                   	  "3              2"\
                   	  "1              1"\
                   	  "4              4"\
                   	  "4411113333111144"; // our game map



extern const float fov = M_PI/3.; // field of view

const size_t rect_w = win_w/(map_w*2);
const size_t rect_h = win_h/map_h;



// DEFINITION USING A FUNCTION NOT PRESENT IN THIS FILE. This is alright actually (no it isn't lol)





























#endif
