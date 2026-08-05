#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
 
#include "raylib.h"
 
 
#define WIN_WIDTH   1280
#define WIN_HEIGHT  720
#define MAX_BALLS   8192
 
 
typedef struct
{
    Vector2 org, vel;
} ball_t;
 
 
float frametime, lasttime;
 
 
int ball_index = 0;
ball_t balls[MAX_BALLS];
 
 
 
//
void ball_spawn(Vector2 org, Vector2 vel)
{
    ball_t *b;
    int x, i;
 
    // round robin
    i = ball_index++ % MAX_BALLS;
    b = &balls[i];
 
    // don't spawn if this particle isn't null yet
    if(b->org.x || b->org.y)
        return;
 
    // spawn particle
    b->org = org;
    b->vel = vel;
}
//
 
//
void ball_update(Vector2 pos)
{
    int x;
    ball_t *b;
 
    // direction of surface being bounced off of
    Vector2 dir, delta;
    float frac; // amount of mass/velocity for each ball to inherit
 
    // loop through balls to update them
    for(x = 0; x < MAX_BALLS; x++)
    {
        b = &balls[x];
 
        // skip unused balls
        if(!b->org.x && !b->org.y)
            continue;
 
        // draw ball at its locacionez w/ velocity linez
        DrawLine(b->org.x, b->org.y, b->org.x + b->vel.x * 0.05, b->org.y + b->vel.y * 0.05, WHITE);
/*
        DrawLine
        (
            b->org.x,
            b->org.y,
            b->org.x + (pos.x - b->org.x) * 0.05,
            b->org.y + (pos.y - b->org.y) * 0.05,
            WHITE
        );
*/
 
        // update motion by velocity
        b->org.x += b->vel.x * frametime;
        b->org.y += b->vel.y * frametime;
        // accelerate velocity
        b->vel.x *= 1.0 + frametime * 5;
        b->vel.y *= 1.0 + frametime * 5;
 
//      b->vel.x += (b->org.x - pos.x) * 0.01;
//      b->vel.y += (b->org.y - pos.y) * 0.01;
//      b->vel.x += (b->org.x - WIN_WIDTH * 0.5) * 0.1;
//      b->vel.y += (b->org.y - WIN_HEIGHT * 0.5) * 0.1;
 
        // detect collision with sidez
        if(b->org.x < 0 || b->org.y < 0 || b->org.x >= WIN_WIDTH || b->org.y >= WIN_HEIGHT)
        {
            // free this particool
            b->org.x = 0;
            b->org.y = 0;
            b->vel.x = 0;
            b->vel.y = 0;
        }
    }
}
//
 
//
int main()
{
    // center around which we're spawning a particle
    Vector2 org = { WIN_WIDTH / 2, WIN_HEIGHT / 4 };
    Vector2 vel = { 200, 0 };
 
    // where we're spawning a particle.
    Vector2 pos, vec;
 
    InitWindow(WIN_WIDTH, WIN_HEIGHT, "wrmhl");
    SetTargetFPS(60);
 
    // null out everything
    memset(balls, 0, sizeof(ball_t) * MAX_BALLS);
 
    srand(GetTime() * 100);
    lasttime = GetTime();
 
    printf("loop\n");
 
    while(!WindowShouldClose())
    {
 
        BeginDrawing();
 
            ClearBackground(DARKGRAY);
 
            // update spawn center position
            org.x += vel.x * frametime;
            org.y += vel.y * frametime;
 
            // always accelerate toward middle of screen (todo: mouse cursor!)
            vel.x += ((WIN_WIDTH / 2) - org.x) * 0.5 * frametime;
            vel.y += ((WIN_HEIGHT / 2) - org.y) * 0.5 * frametime;
            // and move around randomly!
            vel.x += sin(lasttime) * 1;
            vel.y += sin(3 * lasttime) * 1;
 
            int x;
 
            for(x = 0; x < 16; x++)
            {
                // pick random angle
                float angle = (rand() % 360) * (3.14159f / 180);
                float radius = 50; //+ sin(lasttime) * 25;
    
                // velocity vector, and spawn position relative to tunnel position
                vec = (Vector2)
                {
                    cos(angle),
                    -sin(angle)
                };
    
                // particle spawn point is a point on a circle centered on our position
                pos = (Vector2)
                {
                    org.x + vec.x * radius,
                    org.y + vec.y * radius
                };
    
                // set velocitay of particle
                vec.x *= 20;
                vec.y *= 20;
    
                // create new particle
                ball_spawn(pos, vec);
            }
 
            // update particlez to fly away from the current spawn center
            ball_update(pos);
 
            // stats
//          char text[32];
//          sprintf(text, "%d", num_balls);
//          DrawText(text, 10, 10, 20, GREEN);
 
        EndDrawing();
 
        // update timing...
        float t = GetTime();
        frametime = t - lasttime;
        lasttime = t;
    }
 
    return 0;
}
//
