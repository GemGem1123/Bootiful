#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "limine.h"
#include "draw.h"
#include "font.h"

// this function tells the CPU to sleep,
// it returns nothing and never leaves its loop (until a interrupt wakes the CPU)

// Halt and catch fire function.
static void hcf(void) {
    for (;;) {
        asm ("hlt");
    }
}

// These are messages between the kernel and Limine. 
// Before jumping to kmain, Limine reads through these kernel file looking for them.

// "I expect version 6 of the Limine protocol"
__attribute__((used, section(".limine_requests")))
static volatile uint64_t limine_base_revision[] = LIMINE_BASE_REVISION(6);


// "Please set up a screen and tell me where it is"
__attribute__((used, section(".limine_requests")))
static volatile struct limine_framebuffer_request framebuffer_request = {
    .id = LIMINE_FRAMEBUFFER_REQUEST_ID,
    .revision = 0
};

// "My requests begin here"
__attribute__((used, section(".limine_requests_start")))
static volatile uint64_t limine_requests_start_marker[] = LIMINE_REQUESTS_START_MARKER;

// "My requests end here"
__attribute__((used, section(".limine_requests_end")))
static volatile uint64_t limine_requests_end_marker[] = LIMINE_REQUESTS_END_MARKER;

// The following will be our kernel's entry point.
void kmain(void) {

    // Is our protocol version supported?
    // Ensure the bootloader actually understands our base revision (see spec).
    if (LIMINE_BASE_REVISION_SUPPORTED(limine_base_revision) == false) {
        hcf();
    }

    // Did we get a screen?
    // Ensure we got a framebuffer
    // || means if response is NULL, C never evaluates response->framebuffer_count, which would mean reading through a null pointer
    if (framebuffer_request.response == NULL || framebuffer_request.response->framebuffer_count < 1) {
        hcf();
    }

    //test drawing a line 
    struct limine_framebuffer * fb = framebuffer_request.response->framebuffers[0];

    //draw a rectangel 
    //draw_rectangle(fb, 250, 250, 100, 200, 0xffffff);

    // draw gradient 
    //draw_graidient(fb);

    //draw a glyph 
    //draw_string(fb, 250, 250, "HELLO WORLD", 0xffffff, 3);
    //draw_glyph(fb, 200, 250, glyph_Heart, 0xff00bb, 3);
    
    // print(fb, "SCREEN IS ", 0xffffff, 3);
    // print_number(fb, fb->width, 0xffffff, 3);
    // print(fb, " BY ", 0xffffff, 3);
    // print_number(fb, fb->height, 0xffffff, 3);

    for (size_t i = 0; i < 50; i++) {
        print(fb, "LINE ", 0xffffff, 3);
        print_number(fb, i, 0xffffff, 3);
        print(fb, "\n", 0xffffff, 3);
    }
    
    hcf();
} 