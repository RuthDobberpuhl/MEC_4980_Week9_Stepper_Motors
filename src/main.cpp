#include <Arduino.h>
#include "Stepper.h"

Stepper xAxis = Stepper(5,4,3,2,12); // step, dir, minSwitch, maxSwitch, enable
Stepper yAxis = Stepper(6,7,10,9,8);


void setup() {
  xAxis.begin();
  xAxis.enable();
  xAxis.homeBlocking();
  // Set up y axis
  yAxis.begin();
  yAxis.enable();
  yAxis.homeBlocking(); 
}

void loop() {
  xAxis.homeBlocking();
  yAxis.homeBlocking();

  // Function to draw line from (x1,y1) to (x2,y2) using Bresenham's algorithm
  auto drawLine = [](int x1, int y1, int x2, int y2) {
    // Move to the start point first so stepping begins from the correct location
    xAxis.moveToBlocking(x1);
    yAxis.moveToBlocking(y1);
    delay(20);

    int x = x1;
    int y = y1;
    int dx = abs(x2 - x1);
    int sx = (x1 < x2) ? 1 : -1;
    int dy = -abs(y2 - y1);
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx + dy; // error value

    while (true) {
      // If we've reached the end point, stop
      if (x == x2 && y == y2) break;

      int e2 = 2 * err;
      if (e2 >= dy) {
        // step x
        xAxis.setDirection(sx > 0);
        xAxis.stepOnce();
        err += dy;
        x += sx;
      }
      if (e2 <= dx) {
        // step y
        yAxis.setDirection(sy > 0);
        yAxis.stepOnce();
        err += dx;
        y += sy;
      }

      delay(3); // Small delay between micro-steps
    }
  };

  // Draw "HELLO"
  // H
  drawLine(50, 100, 50, 300);
  drawLine(50, 200, 150, 200);
  drawLine(150, 100, 150, 300);
  
  // E
  drawLine(200, 100, 200, 300);
  drawLine(200, 100, 300, 100);
  drawLine(200, 200, 300, 200);
  drawLine(200, 300, 300, 300);

  // L
  drawLine(350, 100, 350, 300);
  drawLine(350, 300, 450, 300);

  // L
  drawLine(500, 100, 500, 300);
  drawLine(500, 300, 600, 300);

  // O
  drawLine(650, 100, 650, 300);
  drawLine(650, 300, 750, 300);
  drawLine(750, 300, 750, 100);
  drawLine(750, 100, 650, 100);


  // Move to new line for "WORLD" (at y=400 to 600)
  // W
  drawLine(50, 400, 50, 600);
  drawLine(50, 600, 100, 500);
  drawLine(100, 500, 150, 600);
  drawLine(150, 600, 150, 400);

  // O
  drawLine(200, 400, 200, 600);
  drawLine(200, 600, 300, 600);
  drawLine(300, 600, 300, 400);
  drawLine(300, 400, 200, 400);

  // R
  drawLine(350, 400, 350, 600);
  drawLine(350, 400, 450, 400);
  drawLine(450, 400, 450, 500);
  drawLine(450, 500, 350, 500);
  drawLine(350, 500, 450, 600);

  // L
  drawLine(500, 400, 500, 600);
  drawLine(500, 600, 600, 600);

  // D
  drawLine(650, 400, 650, 600);
  drawLine(650, 400, 750, 450);
  drawLine(750, 450, 750, 550);
  drawLine(750, 550, 650, 600);

  delay(1000); // Wait 1 second before repeating
}