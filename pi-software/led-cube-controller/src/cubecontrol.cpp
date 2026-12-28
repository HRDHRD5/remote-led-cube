#include "../include/cubecontrol.h"

byte hexToByte(const char number[2])
{
    byte result = 0;
    if (number[0] > 47 && number[0] < 58)
    {
        result += number[0] - 48 << 4;
    } else if (number[0] > 64 && number[0] < 71)
    {
        result += number[0] - 55 << 4;
    }

    if (number[1] > 47 && number[1] < 58)
    {
        result += (number[1] - 48);
    } else if (number[1] > 64 && number[1] < 71)
    {
        result += (number[1] - 55);
    }

    return result;
}

void CubeController::sendFrameUART(const byte frame[FRAME_LENGTH])
{
    Serial1.write(0xf2); // batch update supported
    for (uint32_t i = 0; i < FRAME_LENGTH; i++)
    {
        Serial1.write(frame[i]);
    }
}

void CubeController::updateTime()
{
    uint64_t time = (millisBaseTime + millis() - timeOffset) / 1000;
    hours = (time % 86400) / 3600;
    minutes = (time % 3600) / 60;
    seconds = time % 60;
}

void CubeController::setCoordBrightness(byte x, byte y, byte z, byte brightness)
{
    // Make sure coords are not out of rage:
    if (x >= CUBE_SIDE_LENGTH)
        x = CUBE_SIDE_LENGTH-1;
    if (y >= CUBE_SIDE_LENGTH)
        y = CUBE_SIDE_LENGTH-1;
    if (z >= CUBE_SIDE_LENGTH)
        z = CUBE_SIDE_LENGTH-1;
    if (brightness >= MAXIMUM_BRIGHTNESS)
        brightness = MAXIMUM_BRIGHTNESS - 1;
    for (int i = 0; i < BRIGHTNESS_BITS; ++i)
    {
        if (brightness & (0x01 << i))
            cubeFrame[(z*CUBE_SIDE_LENGTH*BRIGHTNESS_BITS)+(y*BRIGHTNESS_BITS)+i] |= (0x80 >> x);
        else
            cubeFrame[(z*CUBE_SIDE_LENGTH*BRIGHTNESS_BITS)+(y*BRIGHTNESS_BITS)+i] &= (0x80 >> x ^ 0xFF);
    }
}

void CubeController::setCoord(byte x, byte y, byte z, bool on)
{
    if (on)
        setCoordBrightness(x, y, z, MAXIMUM_BRIGHTNESS - 1);
    else
        setCoordBrightness(x, y, z, 0);
}

void CubeController::clear()
{
    memset(cubeFrame, 0, FRAME_LENGTH);
}

const byte* CubeController::getNumberChar(uint number)
{
    if (number > 9)
        return nullptr;

    return charMap[number];
}

void CubeController::setPlane(const byte plane[8], const int x, const int y, const int z, byte orientation)
{
    /* Orientation:
        0 = XY
        1 = XZ
        2 = YZ
        3 = XY reverse
        4 = XZ reverse
        5 = YZ reverse
        6 = XY reverse and inverted
        7 = XZ reverse and inverted
        8 = YZ reverse and inverted
    */
    int x_cord = 0;
    int y_cord = 0;
    int z_cord = 0;
    int a_cord = 0;
    int b_cord = 0;
    for (int a = 0; a < 8; a++)
    {
        a_cord = a;
        if (orientation > 2)
            a_cord = -a_cord;
        for (int b = 0; b < 8; b++)
        {
            b_cord = b;
            if (orientation > 5)
                b_cord = -b_cord;
            if (orientation == 0 || orientation == 3 || orientation == 6)
            {
                x_cord = x+a_cord;
                y_cord = y+b_cord;
                z_cord = z;
            }
            else if (orientation == 1 || orientation == 4 || orientation == 7)
            {
                x_cord = x+a_cord;
                y_cord = y;
                z_cord = z+b_cord;
            }
            else
            {
                x_cord = x;
                y_cord = y+a_cord;
                z_cord = z+b_cord;
            }

            bool coordValue = false;
            if ((plane[a] & 0x80 >> b) > 0)
                coordValue = true;

            if (x_cord >= 0 && x_cord < 8 &&
                y_cord >= 0 && y_cord < 8 &&
                z_cord >= 0 && z_cord < 8)
            {
                setCoord(x_cord, y_cord, z_cord, coordValue);
            }
        }
    }
}

void CubeController::drawLine(byte x1, byte y1, byte z1, byte x2, byte y2, byte z2, bool on)
{
    if (on)
        drawLine(x1, y1, z1, x2, y2, z2, (byte) MAXIMUM_BRIGHTNESS);
    else
        drawLine(x1, y1, z1, x2, y2, z2, (byte) 0);
}

void CubeController::drawLine(byte x1, byte y1, byte z1, byte x2, byte y2, byte z2, byte brightness)
{
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int dz = abs(z2 - z1);
    int xs;
    int ys;
    int zs;
    if (x2 > x1)
        xs = 1;
    else
        xs = -1;
    if (y2 > y1)
        ys = 1;
    else
        ys = -1;
    if (z2 > z1)
        zs = 1;
    else
        zs = -1;

    // Driving axis is X-axis"
    if (dx >= dy && dx >= dz) {
        int p1 = 2 * dy - dx;
        int p2 = 2 * dz - dx;
        while (x1 != x2) {
            x1 += xs;
            if (p1 >= 0) {
                y1 += ys;
                p1 -= 2 * dx;
            }
            if (p2 >= 0) {
                z1 += zs;
                p2 -= 2 * dx;
            }
            p1 += 2 * dy;
            p2 += 2 * dz;
            setCoordBrightness(x1, y1, z1, brightness);
        }

        // Driving axis is Y-axis"
    }
    else if (dy >= dx && dy >= dz) {
        int p1 = 2 * dx - dy;
        int p2 = 2 * dz - dy;
        while (y1 != y2) {
            y1 += ys;
            if (p1 >= 0) {
                x1 += xs;
                p1 -= 2 * dy;
            }
            if (p2 >= 0) {
                z1 += zs;
                p2 -= 2 * dy;
            }
            p1 += 2 * dx;
            p2 += 2 * dz;
            setCoordBrightness(x1, y1, z1, brightness);
        }

        // Driving axis is Z-axis"
    }
    else {
        int p1 = 2 * dy - dz;
        int p2 = 2 * dx - dz;
        while (z1 != z2) {
            z1 += zs;
            if (p1 >= 0) {
                y1 += ys;
                p1 -= 2 * dz;
            }
            if (p2 >= 0) {
                x1 += xs;
                p2 -= 2 * dz;
            }
            p1 += 2 * dy;
            p2 += 2 * dx;
            setCoordBrightness(x1, y1, z1, brightness);
        }
    }
}

void CubeController::drawSphere(int x, int y, int z, int radius, byte brightness)
{
    radius = abs(radius);
    for (int layer = -((int)radius); layer <= radius; ++layer)
    {
        for (int planeRadius = -(radius - abs(layer)); planeRadius <= radius - abs(layer); ++planeRadius)
        {
            for (int linePosition = -(radius - abs(layer) - abs(planeRadius)); linePosition <= radius - abs(layer) - abs(planeRadius); ++linePosition)
            {
                setCoordBrightness(x+linePosition, y+planeRadius, z+layer, brightness);
            }
        }
    }
}

void CubeController::setClockFrameTwoSideClock()
{
    clear();
    if (hours > 9)
        setPlane(charMap[hours / 10], 7, 7, 0, 4);
    setPlane(charMap[hours % 10], 3, 7, 0, 4);
    // setting minutes
    setPlane(charMap[minutes / 10], 0, 6, 0, 5);
    setPlane(charMap[minutes % 10], 0, 2, 0, 5);

    for (int i = 0; i <= seconds; ++i)
    {
        byte j = (i % 15)/2;
        if (i <= 7)
        {
            setCoord(4, 4, 0, true);
            drawLine(4, 4, 0, 7-j, 7, 0, true);
        }
        else if (i <= 15)
        {
            setCoord(3, 4, 0, true);
            drawLine(3, 4, 0, 7-j, 7, 0, true);
        }
        else if (i <= 22)
        {
            setCoord(3, 4, 0, true);
            drawLine(3, 4, 0, 0, 7-j, 0, true);
        }
        else if (i <= 30)
        {
            setCoord(3, 3, 0, true);
            drawLine(3, 3, 0, 0, 7-j, 0, true);
        }
        else if (i <= 37)
        {
            setCoord(3, 3, 0, true);
            drawLine(3, 3, 0, j, 0, 0, true);
        }
        else if (i <= 45)
        {
            setCoord(4, 3, 0, true);
            drawLine(4, 3, 0, j, 0, 0, true);
        }
        else if (i <= 52)
        {
            setCoord(4, 3, 0, true);
            drawLine(4, 3, 0, 7, j, 0, true);
        }
        else if (i <= 59)
        {
            setCoord(4, 3, 0, true);
            drawLine(4, 3, 0, 7, j, 0, true);
        }
    }

    for (int i = 0; i < 20; ++i)
    {
        setCoordBrightness((byte)random(5,8), (byte)random(0,3), (byte)random(1,8), (byte)random(0,MAXIMUM_BRIGHTNESS / 5));
    }
}

void CubeController::setClockFrameThreeSideClock()
{
    clear();

    // Adjust for 12 Hour Format
    if (hours > 12 )
    {
        hours = hours - 12;
    }
    else if (hours == 0)
    {
        hours = 12;
    }

    // setting hour
    if (hours > 9)
        setPlane(charMap[hours / 10], 7, 2, 0, 2);
    setPlane(charMap[hours % 10], 7, 5, 0, 2);
    // setting minutes
    setPlane(charMap[minutes / 10], 1, 0, 0, 1);
    setPlane(charMap[minutes % 10], 5, 0, 0, 1);
    // setting seconds
    setPlane(charMap[seconds / 10], 0, 7, 0, 5);
    setPlane(charMap[seconds % 10], 0, 3, 0, 5);

    if (minutes == 0 && (hourAnimationCounter > 1 || seconds < 5))
    {
        if (hourAnimationCounter > 512)
        {
            hourAnimationCounter = 1;
        }
        else
        {
            // way to complecated spiral animation
            uint32_t inverseC = (512 - hourAnimationCounter);
            int x, y, dx, tmp;
            int dy = -1;
            byte drawn = 0;
            // full layers
            for (int z = 0; z < (inverseC / 64); ++z)
            {
                setPlane(planeOn, 0, 0, z, 0);
            }
            // top layer with spiral
            drawn = 0;
            x = 0;
            y = 0;
            dx = 0;
            tmp = 0;
            dy = -1;
            drawn = 0;
            for (int i = 0; i < 81 && drawn < inverseC % 64; ++i)
            {
                if (x+3 >= 0 && x+3 < 8 && y+3 >= 0 && y+3 < 8)
                {
                    ++drawn;
                    setCoord(x+3, y+3, (inverseC / 64), true);
                }

                if (x == y || (x < 0 && x == -y) || (x > 0 && x == 1-y))
                {
                    tmp = -dy;
                    dy = dx;
                    dx = tmp;
                }
                x += dx;
                y += dy;
                if (x > 10 || y > 10)
                {
                    break;
                }
            }
            ++hourAnimationCounter;
        }
    }
    else {
        // Animation every Minute
        if (seconds < 3)
        {
            if (minuteAnimationCounter < 16)
            {
                setCoord(3, 3, (minuteAnimationCounter/2), true);
                setCoord(3, 3, (minuteAnimationCounter/2)-1, true);
                setCoord(3, 4, (minuteAnimationCounter/2), true);
                setCoord(3, 4, (minuteAnimationCounter/2)-1, true);
                setCoord(4, 3, (minuteAnimationCounter/2), true);
                setCoord(4, 3, (minuteAnimationCounter/2)-1, true);
                setCoord(4, 4, (minuteAnimationCounter/2), true);
                setCoord(4, 4, (minuteAnimationCounter/2)-1, true);
            }
            else if (minuteAnimationCounter < 30)
            {
                byte layer = (32 - minuteAnimationCounter) / 2;
                // for loop defines the number of sparkles
                for (int i = 0; i < 15; ++i)
                {
                    setCoord(random(1,7), random(1,7), random(layer-3, layer), true);
                }
            }
            ++minuteAnimationCounter;
        }
        else
        {
            minuteAnimationCounter = 1;

            // Animation every 10 Seconds
            if (seconds % 10 == 0 && tenSecondAnimationCounter < 10)
            {
                ++tenSecondAnimationCounter;
                setPlane(charMap[seconds / 10], tenSecondAnimationCounter/2, 7, 0, 5);
                setPlane(charMap[seconds % 10], tenSecondAnimationCounter/2, 3, 0, 5);
            }
            else if (seconds % 10 != 0)
            {
                tenSecondAnimationCounter = 1;
            }
        }
    }

    // Seconds Animation Base Plane
    setPlane(secondsArrowMap[seconds % 4], 0, 0, 0, 0);
}

void CubeController::sendFrame(const char *frameHex, uint32_t frameLen)
{
    if (mode != CUBEMODE_REMOTE)
    {
        return;
    }

    digitalWrite(LED_BUILTIN, LOW);
    byte frame[FRAME_LENGTH];

    for (int i = 0; i < FRAME_LENGTH; ++i)
    {
        if (i < frameLen-1)
        {
            frame[i] = hexToByte(frameHex + (2 * i));
        }
        else {
            frame[i] = 0x00;
        }
    }

    sendFrameUART(frame);
    digitalWrite(LED_BUILTIN, HIGH);
}

bool CubeController::setupCustomAnimation(uint maxFrames, uint custom_vars, void (CubeController::*caller)())
{
    if (!this->customAnimationVals)
    {
        randomSeed(millis());
        customAnimationVals = new uint32_t[3+custom_vars];
        customAnimationVals[0] = 0;
        customAnimationVals[1] = maxFrames;
        customAnimationVals[2] = mode;
        setCubeMode(CUBEMODE_ANIMATION);
        running_animation = caller;
        return true;
    }
    return false;
}

bool CubeController::endCustomAnimation()
{
    if (customAnimationVals[0] >= customAnimationVals[1])
    {
        setCubeMode(CubeMode(customAnimationVals[2]));
        running_animation = nullptr;
        delete customAnimationVals;
        customAnimationVals = nullptr;
        animationMaxFrame = 0;
        frameFactor = 0;
        return true;
    }
    customAnimationVals[0] += 1;

    return false;
}

void CubeController::fireworksAnimation()
{
    clear();

    if (frameFactor == 0)
    {
        frameFactor = 3;
    }
    if (animationMaxFrame == 0)
    {
        animationMaxFrame = 100;
    }
    #define EXPLOSION1 3
    #define EXPLOSION2 8
    #define EXPLOSION3 13
    if (setupCustomAnimation(animationMaxFrame*frameFactor, 15, &CubeController::fireworksAnimation))
    {
        // different explosions
        customAnimationVals[EXPLOSION1] = 0;
        customAnimationVals[EXPLOSION2] = 0;
        customAnimationVals[EXPLOSION3] = 0;
    }

    // EXPLOSIONX == Frame Count
    // EXPLOSIONX+1 == X Coord
    // EXPLOSIONX+2 == Y Coord
    // EXPLOSIONX+3 == Max Height
    // EXPLOSIONX+4 == Explosion Radius

    if (customAnimationVals[EXPLOSION1] == 0 && (customAnimationVals[EXPLOSION3] > 7 || customAnimationVals[EXPLOSION3] == 0))
    {
        customAnimationVals[EXPLOSION1] = 1;
        customAnimationVals[EXPLOSION1+1] = random(1, 6);
        customAnimationVals[EXPLOSION1+2] = random(1, 6);
        customAnimationVals[EXPLOSION1+3] = random(2, 7);
        customAnimationVals[EXPLOSION1+4] = random(1, 3);
    }
    else if (customAnimationVals[EXPLOSION2] == 0 && customAnimationVals[EXPLOSION1] > 7)
    {
        customAnimationVals[EXPLOSION2] = 1;
        customAnimationVals[EXPLOSION2+1] = random(1, 6);
        customAnimationVals[EXPLOSION2+2] = random(1, 6);
        customAnimationVals[EXPLOSION2+3] = random(2, 7);
        customAnimationVals[EXPLOSION2+4] = random(1, 3);
    }
    else if(customAnimationVals[EXPLOSION3] == 0 && customAnimationVals[EXPLOSION2] > 7)
    {
        customAnimationVals[EXPLOSION3] = 1;
        customAnimationVals[EXPLOSION3+1] = random(1, 6);
        customAnimationVals[EXPLOSION3+2] = random(1, 6);
        customAnimationVals[EXPLOSION3+3] = random(2, 7);
        customAnimationVals[EXPLOSION3+4] = random(1, 3);
    }

    for (int i = EXPLOSION1; i <= EXPLOSION3; i += 5)
    {
        // make sure that first Frames of count frameFactor are skipped
        if (customAnimationVals[i] == 0)
        {
            continue;
        }
        if (customAnimationVals[i]/frameFactor < customAnimationVals[i+3])
        {
            setCoord(customAnimationVals[i+1], customAnimationVals[i+2], (customAnimationVals[i]/frameFactor), true);
        }
        else if ((customAnimationVals[i]/frameFactor) <= (customAnimationVals[i+3]+(customAnimationVals[i+4]*3)))
        {
            int currentRadius = ((customAnimationVals[i]/frameFactor) - customAnimationVals[i+3])/3;
            drawSphere(customAnimationVals[i+1], customAnimationVals[i+2], customAnimationVals[i+3], currentRadius, MAXIMUM_BRIGHTNESS);
        }
        else {
            customAnimationVals[i] = 0;
            continue;
        }

        customAnimationVals[i] += 1;
    }

    endCustomAnimation();
}

void CubeController::randomZigzagAnimation()
{
    clear();

    if (frameFactor == 0)
    {
        frameFactor = 1;
    }
    if (animationMaxFrame == 0)
    {
        animationMaxFrame = 150;
    }
    #define ZIGZAG_COUNT 100
    #define ZIGZAG_POS_X 3
    #define ZIGZAG_POS_Y 4
    #define ZIGZAG_POS_Z 5

    if (setupCustomAnimation(animationMaxFrame*frameFactor, 3*ZIGZAG_COUNT, &CubeController::randomZigzagAnimation))
    {
        // ZigZag Coordinats. Each is with an offset of 1
        for (int i = 0; i < ZIGZAG_COUNT; ++i)
        {
            customAnimationVals[ZIGZAG_POS_X+(i*3)] = random(0, 7);
            customAnimationVals[ZIGZAG_POS_Y+(i*3)] = random(0, 7);
            customAnimationVals[ZIGZAG_POS_Z+(i*3)] = random(0, 7);
        }
    }

    for (int z = 0; z < ZIGZAG_COUNT*3; z+=3)
    {
        if (customAnimationVals[0] % frameFactor == 0)
        {
            // 0 equals x pos, 1 equals x neg
            // 2 equals y pos, 3 equals y neg
            // 4 equals z pos, 5 equals z neg
            int direction = random(0,5);

            if (direction % 2 == 0)
                customAnimationVals[(ZIGZAG_POS_X+z) + (direction/2)]+=1;
            else
                customAnimationVals[(ZIGZAG_POS_X+z) + (direction/2)]-=1;

            // if postion moves out of bounds, just wrap around
            for (int i = 0; i < 3; ++i)
            {
                if (customAnimationVals[ZIGZAG_POS_X+z+i] < 1)
                    customAnimationVals[ZIGZAG_POS_X+z+i] = CUBE_SIDE_LENGTH;
                else if (customAnimationVals[ZIGZAG_POS_X+z+i] > CUBE_SIDE_LENGTH)
                    customAnimationVals[ZIGZAG_POS_X+z+i] = 1;
            }
        }

        setCoord(customAnimationVals[ZIGZAG_POS_X+z]-1, customAnimationVals[ZIGZAG_POS_Y+z]-1, customAnimationVals[ZIGZAG_POS_Z+z]-1, true);
    }

    endCustomAnimation();
}

void CubeController::glowAnimation()
{
    clear();

    if (frameFactor == 0)
    {
        frameFactor = 5;
    }
    if (animationMaxFrame == 0)
    {
        animationMaxFrame = 150;
    }
    #define GLOW_COUNT 100
    #define GLOW_POS_X 3
    #define GLOW_POS_Y 4
    #define GLOW_POS_Z 5
    #define GLOW_BRIGHTNESS 6

    if (setupCustomAnimation(animationMaxFrame*frameFactor, 4*GLOW_COUNT, &CubeController::glowAnimation))
    {
        // ZigZag Coordinats. Each is with an offset of 1
        for (int i = 0; i < GLOW_COUNT; ++i)
        {
            customAnimationVals[GLOW_POS_X+(i*4)] = random(0, 7);
            customAnimationVals[GLOW_POS_Y+(i*4)] = random(0, 7);
            customAnimationVals[GLOW_POS_Z+(i*4)] = random(0, 7);
            customAnimationVals[GLOW_BRIGHTNESS+(i*4)] = random(0, 31);
        }
    }

    for (int i = 0; i < GLOW_COUNT*4; i+=4)
    {
        if (customAnimationVals[0] % frameFactor == 0)
        {
            if (customAnimationVals[GLOW_BRIGHTNESS+i] >= (2*MAXIMUM_BRIGHTNESS)-1)
            {
                customAnimationVals[GLOW_POS_X+i] = random(0, 7);
                customAnimationVals[GLOW_POS_Y+i] = random(0, 7);
                customAnimationVals[GLOW_POS_Z+i] = random(0, 7);
                customAnimationVals[GLOW_BRIGHTNESS+i] = 0;
            }
            else {
                customAnimationVals[GLOW_BRIGHTNESS+i] += 1;
            }
        }

        if (customAnimationVals[GLOW_BRIGHTNESS+i] < MAXIMUM_BRIGHTNESS)
            setCoordBrightness(customAnimationVals[GLOW_POS_X+i]-1, customAnimationVals[GLOW_POS_Y+i]-1, customAnimationVals[GLOW_POS_Z+i]-1, customAnimationVals[GLOW_BRIGHTNESS+i]);
        else
            setCoordBrightness(customAnimationVals[GLOW_POS_X+i]-1, customAnimationVals[GLOW_POS_Y+i]-1, customAnimationVals[GLOW_POS_Z+i]-1, 31-customAnimationVals[GLOW_BRIGHTNESS+i]);
    }

    endCustomAnimation();
}

void CubeController::pulseAnimation()
{
    if (frameFactor == 0)
    {
        frameFactor = 1;
    }
    if (animationMaxFrame == 0)
    {
        animationMaxFrame = 250;
    }
    #define PULSE_MAX_BRIGHTNESS 8
    #define PULSE_COUNT 2*CUBE_SIDE_LENGTH
    #define PULSE_RADIUS 3
    #define PULSE_ZERO_FRAMES 4

    if (setupCustomAnimation(animationMaxFrame*frameFactor, 1, &CubeController::pulseAnimation))
    {
        customAnimationVals[PULSE_RADIUS] = 0;
    }

    if (customAnimationVals[0] % frameFactor == 0)
    {
        clear();

        for (int z = 0; z < CUBE_SIDE_LENGTH; ++z)
        for (int y = 0; y < CUBE_SIDE_LENGTH; ++y)
        for (int x = 0; x < CUBE_SIDE_LENGTH; ++x)
        {
            int centerX = x < 4 ? 3 : 4;
            int centerY = y < 4 ? 3 : 4;
            int centerZ = z < 4 ? 3 : 4;
            int distance = (abs(centerX - x) + abs(centerY - y) + abs(centerZ - z));

            int brightness = (customAnimationVals[PULSE_RADIUS]-distance) % 16;
            setCoordBrightness(x, y, z, brightness);
        }
        customAnimationVals[PULSE_RADIUS] += 1;
    }

    endCustomAnimation();
}

void CubeController::snakeAnimation()
{
    clear();

    if (frameFactor == 0)
    {
        frameFactor = 8;
    }
    if (animationMaxFrame == 0)
    {
        animationMaxFrame = 50;
    }
    #define SNAKE_LINKS_COUNT 4
    #define SNAKE_POS_X 3
    #define SNAKE_POS_Y 4
    #define SNAKE_POS_Z 5

    if (setupCustomAnimation(animationMaxFrame*frameFactor, 3*SNAKE_LINKS_COUNT, &CubeController::snakeAnimation))
    {
        // ZigZag Coordinats. Each is with an offset of 1
        memset(customAnimationVals+SNAKE_POS_X, 4, 3*SNAKE_LINKS_COUNT);
    }

    if (customAnimationVals[0] % frameFactor == 0)
    {
        bool moved = false;
        while (!moved)
        {
            // shift coords to the next link in the snake
            for (int i = 3*(SNAKE_LINKS_COUNT-2); i >= 0; i-=3)
            {
                customAnimationVals[SNAKE_POS_X+i+3] = customAnimationVals[SNAKE_POS_X+i];
                customAnimationVals[SNAKE_POS_Y+i+3] = customAnimationVals[SNAKE_POS_Y+i];
                customAnimationVals[SNAKE_POS_Z+i+3] = customAnimationVals[SNAKE_POS_Z+i];
            }

            // 0 equals x pos, 1 equals x neg
            // 2 equals y pos, 3 equals y neg
            // 4 equals z pos, 5 equals z neg
            int direction = random(0,5);

            int newCoord;
            uint changingCoord = SNAKE_POS_X + (direction/2);
            if (direction % 2 == 0)
                newCoord = customAnimationVals[changingCoord] + 1;
            else
                newCoord = customAnimationVals[changingCoord] - 1;

            // check if Snake moves back into itself
            if (newCoord == customAnimationVals[changingCoord+3])
                continue; // repeat random direction process

            customAnimationVals[changingCoord] = newCoord;

            // if postion moves out of bounds, just wrap around
            for (int i = 0; i < 3; ++i)
            {
                if (customAnimationVals[SNAKE_POS_X+i] < 1)
                    customAnimationVals[SNAKE_POS_X+i] = CUBE_SIDE_LENGTH;
                else if (customAnimationVals[SNAKE_POS_X+i] > CUBE_SIDE_LENGTH)
                    customAnimationVals[SNAKE_POS_X+i] = 1;
            }

            moved = true;
        }
    }

    for (int link = 0; link < SNAKE_LINKS_COUNT*3; link+=3)
        setCoord(customAnimationVals[SNAKE_POS_X+link]-1, customAnimationVals[SNAKE_POS_Y+link]-1, customAnimationVals[SNAKE_POS_Z+link]-1, true);

    endCustomAnimation();
}

bool CubeController::startAnimation(String name)
{
    if (name == "fireworks")
    {
        fireworksAnimation();
    }
    else if (name == "zigzag")
    {
        randomZigzagAnimation();
    }
    else if (name == "glow")
    {
        glowAnimation();
    }
    else if (name == "pulse")
    {
        pulseAnimation();
    }
    else if (name == "snake")
    {
        snakeAnimation();
    }
    else
    {
        return false;
    }
    return true;
}

void CubeController::stopRunningAnimation()
{
    if (customAnimationVals[0] > 0)
    {
        customAnimationVals[1] = 1;
        CubeMode tmpMode = mode;
        endCustomAnimation();
        setCubeMode(tmpMode);
    }
}

void CubeController::setAnimationLengthAlmostToInfinity()
{
    // this ist 2^32 / 256
    animationMaxFrame = 16777216;
}

void CubeController::update()
{
    updateTime();
    if (mode == CUBEMODE_OFF)
    {
        clear();
        sendFrameUART(cubeFrame);
        return;
    }
    else if (mode == CUBEMODE_CLOCK)
    {
        setClockFrameTwoSideClock();
        sendFrameUART(cubeFrame);
    }
    else if (mode == CUBEMODE_ANIMATION)
    {
        if (running_animation)
        {
            (this->*CubeController::running_animation)();
            sendFrameUART(cubeFrame);
        }
        else
        {
            mode = CUBEMODE_OFF;
        }
    }
    else if (mode == CUBEMODE_ANIMATIONPROVIDER)
    {
        if (currentAnimationProv)
        {
            currentAnimationProv->update();
            sendFrameUART(cubeFrame);
        }
        else
        {
            mode = CUBEMODE_OFF;
        }
    }
}

bool CubeController::animationRunning()
{
    return running_animation != nullptr;
}

void CubeController::setBaseTime(uint64_t mills)
{
    timeOffset = millis();
    millisBaseTime = mills;
}

CubeMode CubeController::getCubeMode()
{
    return mode;
}

void CubeController::setCubeMode(CubeMode _mode)
{
    mode = _mode;
}

void CubeController::registerAnimationProvider(AnimationProvider* _animation)
{
    currentAnimationProv = _animation;
    setCubeMode(CUBEMODE_ANIMATIONPROVIDER);
}

void CubeController::unregisterAnimationProvider()
{
    if (currentAnimationProv)
    {
        currentAnimationProv = nullptr;
        mode = CUBEMODE_OFF;
    }
}

CubeController::CubeController(uint32_t _baudRate)
{
    baudRate = _baudRate;
    Serial1.begin(baudRate, SERIAL_8N1);
    pinMode(LED_BUILTIN, OUTPUT);
}
