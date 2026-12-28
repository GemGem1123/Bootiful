#include "font.h"
#include "limine.h"
#include <stddef.h>

//=====DRAWING TOOLS====

/*  put_pixel()
    A function to place a pixel on the screen 

    take: 
        - fb: A framebuffer struct 
        - x: the x cordinate of the pixel 
        - y: the y cordinate of the puxel 
        - colour: the hex digit you wish the pixels colour to be set to  
*/
void draw_pixel(struct limine_framebuffer * fb, size_t x, size_t y, size_t colour) {

    // index: 
    //  0  1  2 ... | W  W+1 ...   | 2W ...

    // bound checking 
    if (x >= fb->width || y >= fb->height) {
        return;
    }

    // width of a row in bytes 
    uint32_t w_bytes = fb->pitch; 
    // each pixel is 4 bytes wide so width in pixels 
    uint32_t w_pixels = w_bytes/4;  
    
    // where the pixels start 
    volatile uint32_t * pixels = fb->address;

    // get the y position 
    size_t y_mapped = y*w_pixels;
    // update the pixel 
    pixels[y_mapped + x] = colour;
}

/* draw_rectangle()
    A function to draw a filled rectangle of colour on screen 

    take: 
        - fb: A framebuffer struct 
        - x: the x cordinate of the top left corner of the rectangle  
        - y: the y cordinate of the top left corner of the rectangle  
        - height: the hight in pixles, of the rectangel to be drawn 
        - length: the length in pixels, of the rectangel to be drawn 
        - colour: the hex digit you wish the pixels colour to be set to  
*/
void draw_rectangle(struct limine_framebuffer * fb, size_t x, size_t y, size_t hight, size_t length, size_t colour) {

    for (size_t i=0; i<hight; i++) {
       for (size_t j=0; j<length; j++) {
            draw_pixel(fb, (x+j), (y), colour);
       } 
       y++;
    }
}

/* draw_gradient 
    A method to fill the whole screen with a gradient
    black at the top left, getting bluer to the right and reder going down
    
    Takes: 
        - fb: A framebuffer struct 
*/
void draw_graidient(struct limine_framebuffer * fb) {
    // loop over the whole screen 
    size_t width = fb->width; 
    size_t height = fb->height;
   
    for (size_t y=0; y<height; y++) {
       for (size_t x=0; x<width; x++) {
            //scale colour
            size_t blueness = (255 * x) /width;
            size_t redness = (255 * y) /height;
            size_t colour = (redness << 16) + blueness;
            draw_pixel(fb, x, y, colour);
       } 
    }
}

// === TEXT ===

/* draw_glyph()
    Method to draw a single glyph 

    Takes: 
        - fb: A framebuffer struct 
        - x: the x cordinate of the top left corner of the glyph  
        - y: the y cordinate of the top left corner of the glyph  
        - glyph pointer to a array of 8 rows of hex, reprsenting the pixel placment for the glyph 
        - colour: the hex digit you wish the pixels colour to be set to  
*/
void draw_glyph(struct limine_framebuffer * fb, size_t x, size_t y, const uint8_t * glyph, size_t colour, size_t scale) {

    for (size_t i=0; i<8; i++) {
       for (size_t j=0; j<8; j++) {
            // shift to get the bit we want, &1 to remove everything else 
            size_t testbit = (glyph[i] >> (7-j)) & 1;
            if (testbit == 1) {
                draw_rectangle(fb, (x +(j*scale)), y, (scale), (scale), colour);
            }
       } 
       y+=scale;
    }
}

/* draw_string()
    Method to draw a string of characters  

    Takes: 
        - fb: A framebuffer struct 
        - x: the x cordinate of the top left corner of the text box  
        - y: the y cordinate of the top left corner of the text box    
        - String: pointer to a array of characters to print  
        - colour: the hex digit you wish the pixels colour to be set to  
*/
void draw_string(struct limine_framebuffer * fb, size_t x, size_t y, const char* string, size_t colour, size_t scale) {

    for (size_t i = 0; (string[i] != '\0'); i++) {
        // get index in array 
        char current_character = string[i];

        // add spaces 
        if (current_character < 'A' || current_character > 'Z') {
            x+=(8*scale); 
            continue;
        }

        size_t index = current_character - 'A';
        draw_glyph(fb, x, y, font[index], colour, scale);
        x+= (8*scale);
    }
}

// A terminal remebers where it got to, so the next peice of text can carry on from there 
// and so we need to store a position 
static size_t cursor_x = 50;
static size_t cursor_y = 50;

/* print()
    print method, It's like draw_string, but starts at the cursor and moves it as it goes.

    Takes: 
        - fb: A framebuffer struct 
        - String: pointer to a array of characters to print  
        - colour: the hex digit you wish the pixels colour to be set to  
        - scele: scale to size text 
*/
void print(struct limine_framebuffer * fb, const char* string, size_t colour, size_t scale) {

    for (size_t i = 0; (string[i] != '\0'); i++) {
        // get index in array 
        char current_character = string[i];

        if (current_character == '\n' || cursor_x >= ((fb->width) - 20)) {
            cursor_x = 50;
            cursor_y+=(scale*8)+(scale);

            if (current_character == '\n' ) {
                continue;
            }
        }

        // add spaces 
        if (current_character < 'A' || current_character > 'Z') {
            cursor_x+=(8*scale); 
            continue;
        }

        size_t index = current_character - 'A';
        draw_glyph(fb, cursor_x, cursor_y, font[index], colour, scale);
        cursor_x+= (8*scale);
    }
}
