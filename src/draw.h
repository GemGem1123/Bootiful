#pragma once
#include <stddef.h>

/*  put_pixel()
    A function to place a pixel on the screen 

    take: 
        - fb: A framebuffer struct 
        - x: the x cordinate of the pixel 
        - y: the y cordinate of the puxel 
        - colour: the hex digit you wish the pixels colour to be set to  
*/
void draw_pixel(struct limine_framebuffer * fb, size_t x, size_t y, size_t colour);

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
void draw_rectangle(struct limine_framebuffer * fb, size_t x, size_t y, size_t hight, size_t length, size_t colour);

/* draw_gradient 
    A method to fill the whole screen with a gradient
    black at the top left, getting bluer to the right and reder going down
    
    Takes: 
        - fb: A framebuffer struct 
*/
void draw_graidient(struct limine_framebuffer * fb);

// ==== TEXT ====

/* draw_glyph()
    Method to draw a single glyph 

    Takes: 
        - fb: A framebuffer struct 
        - x: the x cordinate of the top left corner of the glyph  
        - y: the y cordinate of the top left corner of the glyph  
        - glyph pointer to a array of 8 rows of hex, reprsenting the pixel placment for the glyph 
        - colour: the hex digit you wish the pixels colour to be set to  
*/
void draw_glyph(struct limine_framebuffer * fb, size_t x, size_t y, const uint8_t * glyph, size_t colour, size_t scale);

/* draw_string()
    Method to draw a string of characters  

    Takes: 
        - fb: A framebuffer struct 
        - x: the x cordinate of the top left corner of the text box  
        - y: the y cordinate of the top left corner of the text box    
        - String: pointer to a array of characters to print  
        - colour: the hex digit you wish the pixels colour to be set to  
*/
void draw_string(struct limine_framebuffer * fb, size_t x, size_t y, const char* string, size_t colour, size_t scale);


/* draw_number()
    Method to draw a string of characters  

    Takes: 
        - fb: A framebuffer struct 
        - x: the x cordinate of the top left corner of the text box  
        - y: the y cordinate of the top left corner of the text box    
        - n: number to print 
        - colour: the hex digit you wish the pixels colour to be set to  
*/
void draw_number(struct limine_framebuffer * fb, size_t x, size_t y, uint64_t n, size_t colour, size_t scale);



// === Kernel Pointer Stuff ===

/* print()
    print method, It's like draw_string, but starts at the cursor and moves it as it goes.

    Takes: 
        - fb: A framebuffer struct 
        - String: pointer to a array of characters to print  
        - colour: the hex digit you wish the pixels colour to be set to  
        - scele: scale to size text 
*/
void print(struct limine_framebuffer * fb, const char* string, size_t colour, size_t scale);

/* print_number()
    print method, It's like draw_number, but starts at the cursor and moves it as it goes.

    Takes: 
        - fb: A framebuffer struct 
        - n: integer to print 
        - colour: the hex digit you wish the pixels colour to be set to  
        - scale: scale to size text 
*/
void print_number(struct limine_framebuffer * fb, uint64_t n, size_t colour, size_t scale);

/* scroll()
    moves every pixel up by one line of ext then clesr the line at the bottom 

    Takes: 
        - fb: A framebuffer struct 
        - line_height: height of each line 
*/
void scroll(struct limine_framebuffer * fb, size_t line_heigth);

/* put_char()
    deals with one character at the cursor

    Takes: 
        - fb: A framebuffer struct 
        - c: a character
        - colour: the hex digit you wish the pixels colour to be set to  
        - scale: scale to size text 
*/
void put_char(struct limine_framebuffer * fb, char c, size_t colour, size_t scale);
