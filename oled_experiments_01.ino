#include "OLED-Display-SOLDERED.h"
#include <math.h>

OLED_Display display;

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// Global timer
uint16_t globalTime = 0;


struct Point3D { float x, y, z; };
struct Point2D { int x, y; };

void interfaceTIEFighterHUD(int frames);       
void interfaceVaderTIETracker(int frames);    
void interfaceSubspaceGrid(int frames);       
void interfaceHyperspaceJump(int frames);     
void interfaceShieldIntegrity(int frames);   
void interfaceImperialDatapad(int frames);   
void interfaceParticleVortex(int frames);    
void interfaceSegmentedBars(int frames);     
void interfaceDynamicClock(int frames);      
void setup()
{
    Serial.begin(115210); // Updated Baud Rate
    if (!display.begin()) {
        Serial.println("Display init failed!");
        for (;;) ;
    }
    display.setTextColor(SSD1306_WHITE);
    display.setTextWrap(false); 
    randomSeed(analogRead(0));
}

void loop()
{
    // 1. NEW: TIE FIGHTER HUD
    interfaceTIEFighterHUD(30);

    // 2. NEW: VADER TIE TRACKER
    interfaceVaderTIETracker(40); 

    // 3. HYPER-WARP GRID (Generic Space)
    interfaceSubspaceGrid(40);

    // 4. NEW: HYPERSPACE JUMP
    interfaceHyperspaceJump(45);

    // 5. NEW: SHIELD INTEGRITY
    interfaceShieldIntegrity(30);

    // 6. NOISE GRAPH (White BG for technical data)
    interfaceNoiseGraph(40);

    // 7. NEW: IMPERIAL DATAPAD (White BG)
    interfaceImperialDatapad(35);

    // 8. PARTICLE VORTEX (Abstract space/energy effect)
    interfaceParticleVortex(40);
    
    // 9. SEGMENTED BAR GRAPH (Generic data display)
    interfaceSegmentedBars(40);
    
    // 10. DYNAMIC CLOCK (Glitching clock)
    interfaceDynamicClock(30);
}

// ================================================================
// UTILITY: NOISE
// ================================================================
uint8_t getNoise(uint16_t x, uint16_t y) {
    uint16_t X = x >> 6; uint16_t Y = y >> 6;
    uint8_t xf = x & 63; uint8_t yf = y & 63;
    auto hash = [](uint16_t i, uint16_t j) -> uint8_t {
        uint32_t h = (uint32_t)i * 374761393 + (uint32_t)j * 668265263;
        h = (h ^ (h >> 13)) * 1274126177; return h >> 24;
    };
    uint8_t tl = hash(X, Y); uint8_t tr = hash(X + 1, Y);
    uint8_t bl = hash(X, Y + 1); uint8_t br = hash(X + 1, Y + 1);
    uint16_t top = (tl * (64 - xf) + tr * xf) >> 6;
    uint16_t bot = (bl * (64 - xf) + br * xf) >> 6;
    return (top * (64 - yf) + bot * yf) >> 6;
}

// ================================================================
// UTILITY: 3D ROTATE (Not directly used in this set but kept for potential)
// ================================================================
Point3D rotate(Point3D p, float ax, float ay, float az) {
    float ty = p.y * cos(ax) - p.z * sin(ax);
    float tz = p.y * sin(ax) + p.z * cos(ax);
    p.y = ty; p.z = tz;
    float tx = p.x * cos(ay) + p.z * sin(ay);
    tz = -p.x * sin(ay) + p.z * cos(ay);
    p.x = tx; p.z = tz;
    tx = p.x * cos(az) - p.y * sin(az);
    ty = p.x * sin(az) + p.y * cos(az);
    p.x = tx; p.y = ty;
    return p;
}

// ================================================================
// TIE FIGHTER HUD
// ================================================================
void interfaceTIEFighterHUD(int frames) {
    int cx = 64, cy = 32;
    for(int f=0; f<frames; f++) {
        display.clearDisplay();
        display.setTextColor(SSD1306_WHITE); // Standard TIE HUD is usually white on black

        // Main targeting reticle (Concentric squares and crosshairs)
        display.drawRect(cx - 20, cy - 20, 40, 40, SSD1306_WHITE);
        display.drawRect(cx - 10, cy - 10, 20, 20, SSD1306_WHITE);
        display.drawFastHLine(cx - 5, cy, 10, SSD1306_WHITE);
        display.drawFastVLine(cx, cy - 5, 10, SSD1306_WHITE);

        // Target brackets (flickering)
        if (f % 4 < 2) {
            display.drawFastHLine(cx - 30, cy - 15, 5, SSD1306_WHITE); // Left
            display.drawFastVLine(cx - 30, cy - 15, 5, SSD1306_WHITE);
            display.drawFastHLine(cx + 25, cy - 15, 5, SSD1306_WHITE); // Right
            display.drawFastVLine(cx + 30, cy - 15, 5, SSD1306_WHITE);
        }
        
        // Enemy signature (a simple triangle or rectangle)
        int enemyX = cx + (int)(sin(f * 0.1) * 20); // Enemy moves slightly
        int enemyY = cy - 10 + (int)(cos(f * 0.15) * 10);
        display.drawTriangle(enemyX, enemyY, enemyX - 5, enemyY + 8, enemyX + 5, enemyY + 8, SSD1306_WHITE);

        // Imperial text elements
        display.setTextSize(1);
        display.setCursor(0, 0); display.print("TARGET: REBEL X");
        display.setCursor(0, 8); display.print("SHIELDS: 80%");
        display.setCursor(90, 8); display.print("SPD: 100%");

        // Weapon status
        if (f > frames - 10) { // Flashing 'FIRE' at the end
             if (f % 2 == 0) display.setCursor(90, 0); display.print("FIRE");
        } else {
            display.setCursor(90, 0); display.print("LASERS");
        }

        globalTime += 1;
        display.display();
    }
}

// ================================================================
// VADER TIE TRACKER
// ================================================================
void interfaceVaderTIETracker(int frames) {
    int cx = 64, cy = 32;
    for(int f=0; f<frames; f++) {
        display.clearDisplay();
        display.setTextColor(SSD1306_WHITE); // Standard Imperial black BG UI

        // Central "eye" of the TIE Advanced x1
        display.drawCircle(cx, cy, 15, SSD1306_WHITE);
        display.drawFastHLine(cx - 10, cy, 20, SSD1306_WHITE);
        display.drawFastVLine(cx, cy - 10, 20, SSD1306_WHITE);

        // Vader's advanced tracking lines (angular, precise)
        float angle = f * 0.2;
        int lineLen = 25 + (int)(sin(f * 0.5) * 5); // Pulsing length

        display.drawLine(cx, cy, cx + (int)(cos(angle) * lineLen), cy + (int)(sin(angle) * lineLen), SSD1306_WHITE);
        display.drawLine(cx, cy, cx + (int)(cos(angle + M_PI / 2) * lineLen), cy + (int)(sin(angle + M_PI / 2) * lineLen), SSD1306_WHITE);
        display.drawLine(cx, cy, cx + (int)(cos(angle + M_PI) * lineLen), cy + (int)(sin(angle + M_PI) * lineLen), SSD1306_WHITE);
        display.drawLine(cx, cy, cx + (int)(cos(angle + 3 * M_PI / 2) * lineLen), cy + (int)(sin(angle + 3 * M_PI / 2) * lineLen), SSD1306_WHITE);

        // Target data stream (scrolling)
        display.setTextSize(1);
        display.setCursor(0, 0); display.print("TRACKING SIGNATURE: LD-17");
        display.setCursor(0, 8); display.print("RANGE: "); display.print(150 - (f * 2)); display.print(" KM");
        
        // Imperial Cog symbol placeholder (simple rects and lines)
        display.drawRect(110, 50, 8, 8, SSD1306_WHITE);
        display.drawFastVLine(114, 50, 8, SSD1306_WHITE);
        display.drawFastHLine(110, 54, 8, SSD1306_WHITE);

        globalTime += 1;
        display.display();
    }
}

// ================================================================
// SUBSPACE GRID 
// ================================================================
void interfaceSubspaceGrid(int frames) {
    int cx = 64;
    int cy = 32;
    const int numRings = 10;
    
    for(int f=0; f<frames; f++) {
        display.clearDisplay();

        if (f % 10 == 0) {
            display.invertDisplay(true);
        } else {
            display.invertDisplay(false);
        }
        
        display.setTextSize(1);
        display.setCursor(2, 2); display.print("HYPER_WARP_GRID"); 
        display.drawFastHLine(0, 10, 128, SSD1306_WHITE);
        
        for (int i = 0; i < numRings; i++) {
            float rawDist = fmod(globalTime * 3.0 + i * 20.0, 80.0); 
            int dist = (int)rawDist; 
            
            if (dist < 5 || dist > 60) continue; 

            int sizeX = dist * 2; 
            int sizeY = dist * 1; 

            int jitter = map(getNoise(dist * 10, globalTime * 5), 0, 255, -1, 1);
            
            display.drawRect(cx - sizeX / 2 + jitter, cy - sizeY / 2 + jitter, sizeX, sizeY, SSD1306_WHITE);

            if (i % 2 == 0) {
                 display.drawFastVLine(cx - sizeX/2 + jitter, cy - sizeY/2 + jitter, sizeY/3, SSD1306_WHITE);
                 display.drawFastVLine(cx + sizeX/2 + jitter, cy - sizeY/2 + jitter, sizeY/3, SSD1306_WHITE);
            }
        }

        display.setCursor(2, 56);
        display.print("FLUX_RATE: "); display.print(random(80, 99)); display.print(" GHz");

        globalTime += 1;
        display.display();
    }
}

// ================================================================
// HYPERSPACE JUMP
// ================================================================
void interfaceHyperspaceJump(int frames) {
    int cx = 64, cy = 32;
    for(int f=0; f<frames; f++) {
        display.clearDisplay();
        display.setTextColor(SSD1306_WHITE);

        // Simulate stars stretching into lines as speed increases
        for(int i=0; i<40; i++) {
            float angle = (i * 0.1) + (globalTime * 0.05); // Subtle rotation
            float dist = (fmod(globalTime * 3.0 + i * 10, 60.0)); // Stars move outwards
            
            int startX = cx + (int)(cos(angle) * dist);
            int startY = cy + (int)(sin(angle) * dist);

            // Lines get longer as 'hyperspace' engages
            int lineLength = map(f, 0, frames, 1, 10);
            int endX = cx + (int)(cos(angle) * (dist + lineLength));
            int endY = cy + (int)(sin(angle) * (dist + lineLength));

            display.drawLine(startX, startY, endX, endY, SSD1306_WHITE);
        }

        // Central text changes as jump engages
        display.setTextSize(2);
        if (f < frames / 3) {
            display.setCursor(30, 28); display.print("PREPARING");
        } else if (f < frames * 2 / 3) {
            display.setCursor(25, 28); display.print("ENGAGING");
        } else {
            display.setCursor(15, 28); display.print("HYPERSPACE");
            if (f % 2 == 0) display.invertDisplay(true); // Flash white at peak jump
            else display.invertDisplay(false);
        }

        globalTime += 1;
        display.display();
    }
}

// ================================================================
// SHIELD INTEGRITY
// ================================================================
void interfaceShieldIntegrity(int frames) {
    int cy = SCREEN_HEIGHT / 2; // FIX: Initialize cy for local scope
    for(int f=0; f<frames; f++) {
        display.clearDisplay();
        display.setTextColor(SSD1306_WHITE);

        display.setTextSize(1);
        display.setCursor(2, 2); display.print("SHIELD_STATUS: ONLINE");
        display.drawRect(0, 0, 128, 64, SSD1306_WHITE); // Outer frame

        int barX = 10;
        int barY = 15;
        int barWidth = 108;
        int barHeight = 10;

        // Main shield bar (goes down over time, with random fluctuations)
        int currentShield = map(f, 0, frames, 100, 20); // Shield drops from 100 to 20
        currentShield += random(-5, 5); // Add some flicker

        if (currentShield < 0) currentShield = 0;
        if (currentShield > 100) currentShield = 100;

        int fillWidth = map(currentShield, 0, 100, 0, barWidth);
        display.drawRect(barX, barY, barWidth, barHeight, SSD1306_WHITE); // Bar outline
        display.fillRect(barX, barY, fillWidth, barHeight, SSD1306_WHITE); // Fill

        // Shield segments/zones
        display.setCursor(barX, barY + barHeight + 5); display.print("FRONT:"); display.print(currentShield + random(-10, 5)); display.print("%");
        display.setCursor(barX, barY + barHeight + 15); display.print("REAR :"); display.print(currentShield + random(-5, 10)); display.print("%");
        display.setCursor(barX, barY + barHeight + 25); display.print("LEFT :"); display.print(currentShield + random(-20, 0)); display.print("%");
        display.setCursor(barX, barY + barHeight + 35); display.print("RIGHT:"); display.print(currentShield + random(0, 15)); display.print("%");

        // Warning if shields are low
        if (currentShield < 30 && f % 2 == 0) {
            display.setTextSize(2);
            display.setCursor(25, cy + 20);
            display.print("CRITICAL");
        }

        globalTime += 1;
        display.display();
    }
}

// ================================================================
// NOISE GRAPH 
// ================================================================
void interfaceNoiseGraph(int frames) {
    int cy = 40; // Centerline for the graph
    int prevY = cy;
    
    for(int f=0; f<frames; f++) {
        display.fillRect(0, 0, 128, 64, SSD1306_WHITE); 
        display.setTextColor(SSD1306_BLACK, SSD1306_WHITE); 

        display.setTextSize(1);
        display.setCursor(2, 2); display.print("SIGNAL ANALYSIS: CAPTURING");
        display.drawFastHLine(0, 10, 128, SSD1306_BLACK);

        // Draw Y-Axis (left) and X-Axis (centerline)
        display.drawFastVLine(5, 10, 54, SSD1306_BLACK);
        display.drawFastHLine(0, cy, 128, SSD1306_BLACK);

        prevY = cy + map(getNoise(0, globalTime * 15), 0, 255, -15, 15); // Reset start point

        // Plot chaotic noise line
        for(int x=6; x<128; x++) {
            uint8_t n = getNoise(x * 5 + globalTime * 5, 100);
            int currY = cy + map(n, 0, 255, -20, 20); 
            
            display.drawLine(x-1, prevY, x, currY, SSD1306_BLACK);
            prevY = currY;
        }
        
        // Status
        display.setCursor(80, 56); 
        display.print("AMP: "); display.print(random(5, 15)); display.print(" mV");

        globalTime += 1;
        display.display();
    }
}

// ================================================================
// IMPERIAL DATAPAD (White BG, Black Text)
// ================================================================
void interfaceImperialDatapad(int frames) {
    for(int f=0; f<frames; f++) {
        display.fillRect(0, 0, 128, 64, SSD1306_WHITE); 
        display.setTextColor(SSD1306_BLACK, SSD1306_WHITE); 

        display.setTextSize(1);
        display.setCursor(2, 2); display.print("IMPERIAL DATAPAD: LOG");
        display.drawRect(0, 0, 128, 64, SSD1306_BLACK); // Outer frame
        display.drawFastHLine(0, 10, 128, SSD1306_BLACK); // Header line

        // Data entries (scrolling, with imperial-style identifiers)
        const char* entries[] = {
            "ID: DS-7",
            "STATUS: GREEN",
            "UNIT: TIE/LN",
            "SECTOR: OUTER RIM",
            "ETA: 00:07:32",
            "ORDER: ENGAGE",
            "AUTH: PALPATINE",
            "CODE: THRAWN-17",
            "ALERT: REBEL CELL",
            "MISSION: SCOUT"
        };
        const int numEntries = sizeof(entries) / sizeof(entries[0]);
        const int lineSpacing = 8;
        
        int scrollOffset = globalTime % (numEntries * lineSpacing);

        for (int i = 0; i < 7; i++) { // Display up to 7 lines at a time
            int currentLineIdx = (globalTime / lineSpacing + i) % numEntries;
            display.setCursor(4, 12 + i * lineSpacing - (globalTime % lineSpacing));
            display.print(entries[currentLineIdx]);
        }
        
        // Imperial Cog at bottom right (simple line art)
        display.drawCircle(115, 52, 6, SSD1306_BLACK);
        display.drawFastVLine(115, 46, 12, SSD1306_BLACK);
        display.drawFastHLine(109, 52, 12, SSD1306_BLACK);

        globalTime += 1;
        display.display();
    }
}

// ================================================================
// PARTICLE VORTEX 
// ================================================================
void interfaceParticleVortex(int frames) {
    int cx = 64; int cy = 32;
    const int numParticles = 30;
    
    for(int f=0; f<frames; f++) {
        display.clearDisplay();

        display.setTextSize(1);
        display.setCursor(2, 2); display.print("VORTEX_FIELD: ACTIVE");
        
        // Draw central eye
        display.drawCircle(cx, cy, 5, SSD1306_WHITE);
        
        // Draw spinning particles
        for(int i=0; i<numParticles; i++) {
            float baseAngle = i * 0.2 + globalTime * 0.1;
            
            float radius = 10.0 + sin(globalTime * 0.05 + i) * 10.0 + 
                           getNoise(i * 10, globalTime * 5) / 25.0; 

            int pullX = (int)(sin(globalTime * 0.1) * 2);
            int pullY = (int)(cos(globalTime * 0.1) * 2);

            int px = cx + pullX + (int)(cos(baseAngle) * radius);
            int py = cy + pullY + (int)(sin(baseAngle) * radius);
            
            display.drawPixel(px, py, SSD1306_WHITE);
            
            if (radius > 10) {
                 int tx = cx + (int)(cos(baseAngle - 0.1) * (radius - 1));
                 int ty = cy + (int)(sin(baseAngle - 0.1) * (radius - 1));
                 display.drawLine(px, py, tx, ty, SSD1306_WHITE);
            }
        }
        
        display.setCursor(80, 56); display.print("SPIN: "); display.print(random(10, 99)); display.print(" RPS");

        globalTime += 1;
        display.display();
    }
}


// ================================================================
//SEGMENTED BAR GRAPH 
// ================================================================
void interfaceSegmentedBars(int frames) {
    const int numSegments = 5;
    const int segmentWidth = 20;
    const int gap = 5;
    
    for(int f=0; f<frames; f++) {
        display.clearDisplay();

        display.setTextSize(1);
        display.setCursor(2, 2); display.print("MULTI_CHANNEL_DATA");
        
        int xPos = 4;
        for (int i = 0; i < numSegments; i++) {
            
            display.setCursor(xPos, 12); display.print(i + 1);
            display.drawFastVLine(xPos + segmentWidth / 2, 10, 5, SSD1306_WHITE); 

            uint8_t noiseVal = getNoise(i * 50, globalTime * 15);
            int barHeight = map(noiseVal, 0, 255, 5, 40); 
            
            int yStart = 63 - barHeight;
            
            display.fillRect(xPos, yStart, segmentWidth, barHeight, SSD1306_WHITE);

            int dataY = map(getNoise(i * 30, globalTime * 10 + 100), 0, 255, 20, 50);
            display.drawPixel(xPos + segmentWidth / 2, dataY, SSD1306_INVERSE);

            xPos += segmentWidth + gap;
        }
        
        globalTime += 1;
        display.display();
    }
}

// ================================================================
// DYNAMIC CLOCK 
// ================================================================
void interfaceDynamicClock(int frames) {
    for(int f=0; f<frames; f++) {
        display.clearDisplay();

        display.setTextSize(1);
        display.setCursor(2, 2); display.print("TIME_LOCK: FAIL");

        int h1 = random(0, 9);
        int h2 = random(0, 9);
        int m1 = random(0, 9);
        int m2 = random(0, 9);
        
        if (f > frames / 2) {
            h1 = 1; h2 = 7; 
            if (f % 5 == 0) { 
                m1 = 4; m2 = random(0, 9);
            } else {
                m1 = 4; m2 = 2;
            }
        }

        display.setTextSize(3);
        display.setCursor(15, 20); 

        display.print(h1);
        display.print(h2);
        
        display.setTextSize(3);
        if (f % 4 < 2) {
             display.print(":");
        } else {
             display.print(" ");
        }
        
        display.print(m1);
        display.print(m2);

        display.setTextSize(1);
        display.setCursor(2, 56); 
        display.print("SYNC: "); display.print(f < frames/2 ? "NO" : "YES");
        
        globalTime += 1;
        display.display();
    }
}