#ifndef GUI_H
#define GUI_H

#include "st7735s.h"
#include "stm32l4xx_hal.h"
#include <stdio.h>

// UI Coordinate Definitions
#define LCD_WIDTH                   160
#define LCD_HEIGHT                  128

#define LIVINGROOM_STRING_X         15
#define LIVINGROOM_STRING_Y         32
#define BEDROOM_STRING_X            15
#define BEDROOM_STRING_Y            85

#define LIVINGROOM_DIMSTR_X         15
#define LIVINGROOM_DIMSTR_Y         48
#define BEDROOM_DIMSTR_X            15
#define BEDROOM_DIMSTR_Y            101

#define LIVINGROOM_BBOX_X           80
#define LIVINGROOM_BBOX_Y           48
#define BEDROOM_BBOX_X              80
#define BEDROOM_BBOX_Y              101

#define BBOX_WIDTH                  60
#define BBOX_HEIGHT                 7

#define LIVINGROOM_CIRC_X           140
#define LIVINGROOM_CIRC_Y           35
#define BEDROOM_CIRC_X              140
#define BEDROOM_CIRC_Y              88

#define CIRC_RADIUS                 5

#define LIVINGROOM_EXBBOX_X         5
#define LIVINGROOM_EXBBOX_Y         25
#define BEDROOM_EXBBOX_X            5
#define BEDROOM_EXBBOX_Y            78

#define EXBBOX_WIDTH                150
#define EXBBOX_HEIGHT               45

#define LOGIN_LINE_WIDTH            7
#define LOGIN_LINE_SPACING          12

typedef enum {
    SCENE_LOGIN,
    SCENE_IDLE,
    SCENE_MANUAL,
    SCENE_AUTO
} scene_t;

typedef struct {
    uint8_t dim1;
    uint8_t dim2;
} dim_values;

typedef enum {
    ZONE_LIVING_ROOM,
    ZONE_BEDROOM
} active_zone_t;

// Extern variables defined in main.c
extern st7735s lcd;
extern volatile int drawingZones;
extern volatile dim_values dim;
extern volatile active_zone_t active_zone;
extern volatile scene_t current_scene;
extern bool is_zone_changed;
extern bool is_auto_mode;
extern bool is_manual_mode;
extern bool led1_state;
extern bool led2_state;
extern bool pir_state;


void GUI_ClearArea(uint16_t x, uint16_t y, uint16_t w, uint16_t h) {
    st7735s_drawRect(&lcd, x, y, w, h, ST7735S_BLACK);
}

void Draw_Header(void) {
    st7735s_drawRect(&lcd, 0, 0, LCD_WIDTH, 16, ST7735S_BLUE);
    
    if (current_scene == SCENE_MANUAL) {
        st7735s_drawString(&lcd, 30, 5, "MANUAL MODE", ST7735S_WHITE, ST7735S_BLUE);
    } else if (current_scene == SCENE_AUTO) {
        st7735s_drawString(&lcd, 35, 5, "AUTO MODE", ST7735S_WHITE, ST7735S_BLUE);
    } else {
        st7735s_drawString(&lcd, 35, 5, "SMART LIGHTING", ST7735S_WHITE, ST7735S_BLUE);
    }
}

void Draw_LoginScreen_nums(uint8_t x1, uint8_t x2, uint8_t x3, uint8_t x4) {
    char buf[2]; 
    uint8_t nums[4] = {x1, x2, x3, x4};
    
    for (int i = 0; i < 4; i++) {
        snprintf(buf, sizeof(buf), "%d", nums[i]);
        st7735s_drawString(&lcd, 20 + (i * LOGIN_LINE_SPACING), 80, buf, ST7735S_WHITE, ST7735S_BLACK);
    }
}

void Draw_LoginScreen(void) {
    st7735s_fillScreen(&lcd, ST7735S_BLACK);
    Draw_Header();
    st7735s_drawString(&lcd, 5, 30, "Welcome to Smart Lighting", ST7735S_CYAN, ST7735S_BLACK);

    HAL_Delay(1500);
    GUI_ClearArea(5, 30, 150, 20); // Clear only the welcome text
    st7735s_drawString(&lcd, 10, 40, "Enter correct password", ST7735S_CYAN, ST7735S_BLACK);

    for (int i = 0; i < 4; i++) {
        uint16_t x_start = 20 + (i * LOGIN_LINE_SPACING);
        st7735s_drawLine(&lcd, x_start, 90, x_start + LOGIN_LINE_WIDTH, 90, ST7735S_WHITE);
    }
    Draw_LoginScreen_nums(0, 0, 0, 0);
}

void Draw_Login_Passed(void) {
    st7735s_fillScreen(&lcd, ST7735S_BLACK);
    Draw_Header();
    st7735s_drawString(&lcd, 30, 60, "ACCESS GRANTED", ST7735S_GREEN, ST7735S_BLACK);
    HAL_Delay(1500);
}

void Draw_Dashboard_Static(void) {
    st7735s_fillScreen(&lcd, ST7735S_BLACK);
    Draw_Header();

    // The dynamic update functions below will handle the 
    // coloring based on which zone is active.
    drawingZones = 0; 
}

void Update_Dashboard_Dynamic_LivingRoom(int dim_val, float temp, float prev_temp) {
    if (drawingZones == 0) {
        if(is_manual_mode){
        // Bedroom (Inactive - Red)
        st7735s_drawBoundingBox(&lcd, BEDROOM_EXBBOX_X, BEDROOM_EXBBOX_Y, EXBBOX_WIDTH, EXBBOX_HEIGHT, ST7735S_RED);
        st7735s_drawString(&lcd, BEDROOM_STRING_X, BEDROOM_STRING_Y, "Bedroom", ST7735S_RED, ST7735S_BLACK);
        st7735s_drawFilledCircle(&lcd, BEDROOM_CIRC_X, BEDROOM_CIRC_Y, CIRC_RADIUS, ST7735S_RED);
        st7735s_drawFloat(&lcd, BEDROOM_DIMSTR_X, BEDROOM_DIMSTR_Y, (float)dim.dim2, "Dim:", "", ST7735S_RED, ST7735S_BLACK);
        st7735s_drawBoundingBox(&lcd, BEDROOM_BBOX_X, BEDROOM_BBOX_Y, BBOX_WIDTH, BBOX_HEIGHT, ST7735S_RED);

        // Living Room (Active - White/Green)
        st7735s_drawBoundingBox(&lcd, LIVINGROOM_EXBBOX_X, LIVINGROOM_EXBBOX_Y, EXBBOX_WIDTH, EXBBOX_HEIGHT, ST7735S_WHITE);
        st7735s_drawString(&lcd, LIVINGROOM_STRING_X, LIVINGROOM_STRING_Y, "Living Room", ST7735S_WHITE, ST7735S_BLACK);
        st7735s_drawFilledCircle(&lcd, LIVINGROOM_CIRC_X, LIVINGROOM_CIRC_Y, CIRC_RADIUS, ST7735S_GREEN);
        st7735s_drawBoundingBox(&lcd, LIVINGROOM_BBOX_X, LIVINGROOM_BBOX_Y, BBOX_WIDTH, BBOX_HEIGHT, ST7735S_WHITE);
        drawingZones = 1; 
        }

    }


    if (is_auto_mode) {
        st7735s_drawRect(&lcd, LIVINGROOM_BBOX_X + 1 , LIVINGROOM_BBOX_Y + 1, 58, 5, ST7735S_BLACK);
        st7735s_drawRect(&lcd, BEDROOM_BBOX_X + 1, BEDROOM_BBOX_Y + 1, 58, 5, ST7735S_BLACK);
        if(led1_state || pir_state) {
            // Living Room (Active - White/Green)
            st7735s_drawBoundingBox(&lcd, LIVINGROOM_EXBBOX_X, LIVINGROOM_EXBBOX_Y, EXBBOX_WIDTH, EXBBOX_HEIGHT, ST7735S_WHITE);
            st7735s_drawString(&lcd, LIVINGROOM_STRING_X, LIVINGROOM_STRING_Y, "Living Room", ST7735S_WHITE, ST7735S_BLACK);
            st7735s_drawFilledCircle(&lcd, LIVINGROOM_CIRC_X, LIVINGROOM_CIRC_Y, CIRC_RADIUS, ST7735S_GREEN);
            st7735s_drawBoundingBox(&lcd, LIVINGROOM_BBOX_X, LIVINGROOM_BBOX_Y, BBOX_WIDTH, BBOX_HEIGHT, ST7735S_WHITE);
            st7735s_drawString(&lcd, LIVINGROOM_DIMSTR_X, LIVINGROOM_DIMSTR_Y, "AUTO", ST7735S_GREEN, ST7735S_BLACK);
        } else {
            // Living Room (Inactive - Red)
            st7735s_drawBoundingBox(&lcd, LIVINGROOM_EXBBOX_X, LIVINGROOM_EXBBOX_Y, EXBBOX_WIDTH, EXBBOX_HEIGHT, ST7735S_RED);
            st7735s_drawString(&lcd, LIVINGROOM_STRING_X, LIVINGROOM_STRING_Y, "Living Room", ST7735S_RED, ST7735S_BLACK);
            st7735s_drawFilledCircle(&lcd, LIVINGROOM_CIRC_X, LIVINGROOM_CIRC_Y, CIRC_RADIUS, ST7735S_RED);
            st7735s_drawBoundingBox(&lcd, LIVINGROOM_BBOX_X, LIVINGROOM_BBOX_Y, BBOX_WIDTH, BBOX_HEIGHT, ST7735S_RED);
            st7735s_drawString(&lcd, LIVINGROOM_DIMSTR_X, LIVINGROOM_DIMSTR_Y, "AUTO", ST7735S_RED, ST7735S_BLACK);
        }

        if(led2_state) {
            // Bedroom (Active - White/Green)
            st7735s_drawBoundingBox(&lcd, BEDROOM_EXBBOX_X, BEDROOM_EXBBOX_Y, EXBBOX_WIDTH, EXBBOX_HEIGHT, ST7735S_WHITE);
            st7735s_drawString(&lcd, BEDROOM_STRING_X, BEDROOM_STRING_Y, "Bedroom", ST7735S_WHITE, ST7735S_BLACK);
            st7735s_drawFilledCircle(&lcd, BEDROOM_CIRC_X, BEDROOM_CIRC_Y, CIRC_RADIUS, ST7735S_GREEN);
            st7735s_drawBoundingBox(&lcd, BEDROOM_BBOX_X, BEDROOM_BBOX_Y, BBOX_WIDTH, BBOX_HEIGHT, ST7735S_WHITE);
            st7735s_drawString(&lcd, BEDROOM_DIMSTR_X, BEDROOM_DIMSTR_Y, "AUTO", ST7735S_GREEN, ST7735S_BLACK);
            // Bedroom (Inactive - Red)
        } else {
            st7735s_drawBoundingBox(&lcd, BEDROOM_EXBBOX_X, BEDROOM_EXBBOX_Y, EXBBOX_WIDTH, EXBBOX_HEIGHT, ST7735S_RED);
            st7735s_drawString(&lcd, BEDROOM_STRING_X, BEDROOM_STRING_Y, "Bedroom", ST7735S_RED, ST7735S_BLACK);
            st7735s_drawFilledCircle(&lcd, BEDROOM_CIRC_X, BEDROOM_CIRC_Y, CIRC_RADIUS, ST7735S_RED);
            st7735s_drawBoundingBox(&lcd, BEDROOM_BBOX_X, BEDROOM_BBOX_Y, BBOX_WIDTH, BBOX_HEIGHT, ST7735S_RED);
            st7735s_drawString(&lcd, BEDROOM_DIMSTR_X, BEDROOM_DIMSTR_Y, "AUTO", ST7735S_RED, ST7735S_BLACK);
        }  
    }

    
    
    if(is_manual_mode) {
        // ProgressBar logic
        uint16_t fill_width = (58 * dim_val) / 100; 
        st7735s_drawRect(&lcd, LIVINGROOM_BBOX_X + 1, LIVINGROOM_BBOX_Y + 1, fill_width, 5, ST7735S_YELLOW);
        st7735s_drawRect(&lcd, LIVINGROOM_BBOX_X + 1 + fill_width, LIVINGROOM_BBOX_Y + 1, 58 - fill_width, 5, ST7735S_BLACK);
        st7735s_drawFloat(&lcd, LIVINGROOM_DIMSTR_X, LIVINGROOM_DIMSTR_Y, (float)dim_val, "Dim:", "", ST7735S_YELLOW, ST7735S_BLACK);
    }

    if (temp != prev_temp || is_zone_changed) {
        st7735s_drawFloat(&lcd, 110, 5, temp, "", "C", ST7735S_CYAN, ST7735S_BLUE);
    }
    is_zone_changed = false;
}

void Update_Dashboard_Dynamic_Bedroom(int dim_val, float temp, float prev_temp) {
    if (drawingZones == 0) {
        if(is_manual_mode){
            // Living Room (Inactive - Red)
            st7735s_drawBoundingBox(&lcd, LIVINGROOM_EXBBOX_X, LIVINGROOM_EXBBOX_Y, EXBBOX_WIDTH, EXBBOX_HEIGHT, ST7735S_RED);
            st7735s_drawString(&lcd, LIVINGROOM_STRING_X, LIVINGROOM_STRING_Y, "Living Room", ST7735S_RED, ST7735S_BLACK);
            st7735s_drawFilledCircle(&lcd, LIVINGROOM_CIRC_X, LIVINGROOM_CIRC_Y, CIRC_RADIUS, ST7735S_RED);
            st7735s_drawFloat(&lcd, LIVINGROOM_DIMSTR_X, LIVINGROOM_DIMSTR_Y, (float)dim.dim1, "Dim:", "", ST7735S_RED, ST7735S_BLACK);
            st7735s_drawBoundingBox(&lcd, LIVINGROOM_BBOX_X, LIVINGROOM_BBOX_Y, BBOX_WIDTH, BBOX_HEIGHT, ST7735S_RED);

            // Bedroom (Active - White/Green)
            st7735s_drawBoundingBox(&lcd, BEDROOM_EXBBOX_X, BEDROOM_EXBBOX_Y, EXBBOX_WIDTH, EXBBOX_HEIGHT, ST7735S_WHITE);
            st7735s_drawString(&lcd, BEDROOM_STRING_X, BEDROOM_STRING_Y, "Bedroom", ST7735S_WHITE, ST7735S_BLACK);
            st7735s_drawFilledCircle(&lcd, BEDROOM_CIRC_X, BEDROOM_CIRC_Y, CIRC_RADIUS, ST7735S_GREEN);
            st7735s_drawBoundingBox(&lcd, BEDROOM_BBOX_X, BEDROOM_BBOX_Y, BBOX_WIDTH, BBOX_HEIGHT, ST7735S_WHITE);

            drawingZones = 1;
        }
    }

    if (is_auto_mode) {
        st7735s_drawRect(&lcd, LIVINGROOM_BBOX_X + 1 , LIVINGROOM_BBOX_Y + 1, 58, 5, ST7735S_BLACK);
        st7735s_drawRect(&lcd, BEDROOM_BBOX_X + 1, BEDROOM_BBOX_Y + 1, 58, 5, ST7735S_BLACK);
        if(led1_state || pir_state) {
            // Living Room (Active - White/Green)
            st7735s_drawBoundingBox(&lcd, LIVINGROOM_EXBBOX_X, LIVINGROOM_EXBBOX_Y, EXBBOX_WIDTH, EXBBOX_HEIGHT, ST7735S_WHITE);
            st7735s_drawString(&lcd, LIVINGROOM_STRING_X, LIVINGROOM_STRING_Y, "Living Room", ST7735S_WHITE, ST7735S_BLACK);
            st7735s_drawFilledCircle(&lcd, LIVINGROOM_CIRC_X, LIVINGROOM_CIRC_Y, CIRC_RADIUS, ST7735S_GREEN);
            st7735s_drawBoundingBox(&lcd, LIVINGROOM_BBOX_X, LIVINGROOM_BBOX_Y, BBOX_WIDTH, BBOX_HEIGHT, ST7735S_WHITE);
            st7735s_drawString(&lcd, LIVINGROOM_DIMSTR_X, LIVINGROOM_DIMSTR_Y, "AUTO", ST7735S_GREEN, ST7735S_BLACK);
        } else {
            // Living Room (Inactive - Red)
            st7735s_drawBoundingBox(&lcd, LIVINGROOM_EXBBOX_X, LIVINGROOM_EXBBOX_Y, EXBBOX_WIDTH, EXBBOX_HEIGHT, ST7735S_RED);
            st7735s_drawString(&lcd, LIVINGROOM_STRING_X, LIVINGROOM_STRING_Y, "Living Room", ST7735S_RED, ST7735S_BLACK);
            st7735s_drawFilledCircle(&lcd, LIVINGROOM_CIRC_X, LIVINGROOM_CIRC_Y, CIRC_RADIUS, ST7735S_RED);
            st7735s_drawBoundingBox(&lcd, LIVINGROOM_BBOX_X, LIVINGROOM_BBOX_Y, BBOX_WIDTH, BBOX_HEIGHT, ST7735S_RED);
            st7735s_drawString(&lcd, LIVINGROOM_DIMSTR_X, LIVINGROOM_DIMSTR_Y, "AUTO", ST7735S_RED, ST7735S_BLACK);
        }

        if(led2_state) {
            // Bedroom (Active - White/Green)
            st7735s_drawBoundingBox(&lcd, BEDROOM_EXBBOX_X, BEDROOM_EXBBOX_Y, EXBBOX_WIDTH, EXBBOX_HEIGHT, ST7735S_WHITE);
            st7735s_drawString(&lcd, BEDROOM_STRING_X, BEDROOM_STRING_Y, "Bedroom", ST7735S_WHITE, ST7735S_BLACK);
            st7735s_drawFilledCircle(&lcd, BEDROOM_CIRC_X, BEDROOM_CIRC_Y, CIRC_RADIUS, ST7735S_GREEN);
            st7735s_drawBoundingBox(&lcd, BEDROOM_BBOX_X, BEDROOM_BBOX_Y, BBOX_WIDTH, BBOX_HEIGHT, ST7735S_WHITE);
            st7735s_drawString(&lcd, BEDROOM_DIMSTR_X, BEDROOM_DIMSTR_Y, "AUTO", ST7735S_GREEN, ST7735S_BLACK);
            // Bedroom (Inactive - Red)
        } else {
            st7735s_drawBoundingBox(&lcd, BEDROOM_EXBBOX_X, BEDROOM_EXBBOX_Y, EXBBOX_WIDTH, EXBBOX_HEIGHT, ST7735S_RED);
            st7735s_drawString(&lcd, BEDROOM_STRING_X, BEDROOM_STRING_Y, "Bedroom", ST7735S_RED, ST7735S_BLACK);
            st7735s_drawFilledCircle(&lcd, BEDROOM_CIRC_X, BEDROOM_CIRC_Y, CIRC_RADIUS, ST7735S_RED);
            st7735s_drawBoundingBox(&lcd, BEDROOM_BBOX_X, BEDROOM_BBOX_Y, BBOX_WIDTH, BBOX_HEIGHT, ST7735S_RED);
            st7735s_drawString(&lcd, BEDROOM_DIMSTR_X, BEDROOM_DIMSTR_Y, "AUTO", ST7735S_RED, ST7735S_BLACK);
        }  
    }

    
    
    if(is_manual_mode) {
        // ProgressBar logic
        uint16_t fill_width = (58 * dim_val) / 100; 
        st7735s_drawRect(&lcd, BEDROOM_BBOX_X + 1, BEDROOM_BBOX_Y + 1, fill_width, 5, ST7735S_YELLOW);
        st7735s_drawRect(&lcd, BEDROOM_BBOX_X + 1 + fill_width, BEDROOM_BBOX_Y + 1, 58 - fill_width, 5, ST7735S_BLACK);
        st7735s_drawFloat(&lcd, BEDROOM_DIMSTR_X, BEDROOM_DIMSTR_Y, (float)dim_val, "Dim:", "", ST7735S_YELLOW, ST7735S_BLACK);
    }

    if (temp != prev_temp || is_zone_changed) {
        st7735s_drawFloat(&lcd, 110, 5, temp, "", "C", ST7735S_CYAN, ST7735S_BLUE);
    }
    is_zone_changed = false;
}

void Update_Dashboard_Dynamic(volatile dim_values* dim_ptr, float temp, float prev_temp) {
    switch (active_zone) {
        case ZONE_LIVING_ROOM:
            Update_Dashboard_Dynamic_LivingRoom(dim_ptr->dim1, temp, prev_temp);
            break;
        case ZONE_BEDROOM:
            Update_Dashboard_Dynamic_Bedroom(dim_ptr->dim2, temp, prev_temp);
            break;
    }
}

#endif /* GUI_H */