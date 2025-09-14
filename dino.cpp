#include <raylib.h>
#include <vector>

enum GameState { MENU, PLAYING, GAME_OVER };
GameState gameState = MENU;

struct Dino {
    Texture2D frames[4];   // Dino animation frames
    int frameCount;
    int currentFrame;
    float frameTime;       // How long each frame lasts
    float frameTimer;
    Vector2 position;
    float speedY;
    bool isJumping;
};
struct obstacle{
    Texture2D texture;
    Vector2 position;
    float speedX;
    
};
std:: vector <obstacle> obstacles;

     //obs movement
        void SpawnObstacleGroup(std::vector<obstacle>& obstacles, Texture2D obstacleTex, int screenWidth, float groundY) {
            int groupSize = GetRandomValue(1, 3);  // 1–3 obstacles in a group
            int baseX =  -GetRandomValue(200, 500); // gap before the group

             for (int i = 0; i < groupSize; i++) {
                obstacle obs;
                obs.texture = obstacleTex;
                
                obs.position.x = baseX + i * GetRandomValue(50, 90); // small gap inside group
                obs.position.y = 250; // ground level (adjust for your game)
                obstacles.push_back(obs); 
        
            }
        
        }

int main(){
    int screenWidth = 1000;
    int screenHeight = 600;
    InitWindow(screenWidth,screenHeight,"DINO");
    InitAudioDevice();
    SetTargetFPS(60);
    
    //ground setup
    float groundX = 0;
    float groundSpeed = 7;
    float cloudX = 0;
    float cloudSpeed = 2;
    int score = 0;
    
    //load textures
     Texture2D groundTex = LoadTexture("ground.jpg");
     Texture2D BgTex = LoadTexture("clouds.png");
     Music bgMusic = LoadMusicStream("bg.wav");
     Sound overSound = LoadSound("over.wav");
   // Dino setup (fixed position)
    Dino dino = {};
    dino.frames[0] = LoadTexture("dino1.png");
    dino.frames[1] = LoadTexture("dino2.png");
    dino.frames[2] = LoadTexture("dino3.png");
    dino.frames[3] = LoadTexture("dino4.png");
    dino.frameCount = 4;
    dino.currentFrame = 0;
    dino.frameTime = 0.15f;
    dino.frameTimer = 0.0f;

    const float groundY = screenHeight - groundTex.height;
    dino.position = {700, groundY - (float)dino.frames[0].height};
    dino.speedY = 0;
    dino.isJumping = false;

    
    //obs setup 
    
    Texture2D obstacleTex = LoadTexture("cactus.png");
  
    float spawntimer = 0.0f;
    float quitMessageTimer = 0.0;
    bool start = false;
    while (!WindowShouldClose()){
        BeginDrawing();
        ClearBackground(SKYBLUE);
        UpdateMusicStream(bgMusic);
    

        if(gameState==MENU){
            DrawText("Press Enter to start",225,300,50,ORANGE);
            if(IsKeyPressed(KEY_ENTER)){
                 // Reset game before starting
                obstacles.clear();
                dino.position.y = groundY - dino.frames[0].height;
                dino.isJumping = false;
                dino.speedY = 0;
                spawntimer = 0;
                groundX = 0;
                cloudX = 0;
                gameState = PLAYING;
                PlayMusicStream(bgMusic);
                SetMusicVolume(bgMusic,0.5f);
               

        }
        }

        else if(gameState == PLAYING){
          score++;
            //dino jump and animation
            if(IsKeyPressed(KEY_SPACE)&&!dino.isJumping){
                dino.isJumping = true;
                dino.speedY = -15;
            }
            if(dino.isJumping){
                dino.position.y += dino.speedY;
                dino.speedY += 0.5;
                if (dino.position.y >= groundY - dino.frames[0].height) {
                    dino.position.y = groundY - dino.frames[0].height;
                    dino.isJumping = false;
                    dino.speedY = 0;
                }
            }
            
            // Dino animation update
            if (!dino.isJumping) {
                dino.frameTimer += GetFrameTime();
                if (dino.frameTimer >= dino.frameTime) {
                    dino.frameTimer = 0.0f;
                    dino.currentFrame++;
                    if (dino.currentFrame >= dino.frameCount) {
                        dino.currentFrame = 0;
                    }
                }
            } else {
                dino.currentFrame = 0; // freeze on first frame while jumping
            }
          
           //ground loading
            groundX += groundSpeed;
            if(groundX >= groundTex.width){
                    groundX =0;
                }
            cloudX += cloudSpeed;
            if(cloudX >=BgTex.width){
                cloudX = 0;
            }    
            
            // spawning obstacles
            spawntimer += GetFrameTime();
            if(spawntimer >= 2.0f){
                    SpawnObstacleGroup(obstacles, obstacleTex, screenWidth, groundY);
                    spawntimer = 0.0f;
            }

            DrawTexture(BgTex,cloudX,0,WHITE);
            DrawTexture(BgTex,cloudX-screenWidth,0,WHITE);


            //collision and obstacle movement
            for(int i =0; i<obstacles.size(); i++){
                obstacles[i].position.x += groundSpeed;

               Rectangle dinoRect = {
                    dino.position.x+10,
                    dino.position.y,
                    (float)dino.frames[dino.currentFrame].width-20,
                    (float)dino.frames[dino.currentFrame].height - 30
                };
                Rectangle obsRect = {
                    obstacles[i].position.x+80,
                    obstacles[i].position.y+30,
                    50,
                    200
                };
                if(CheckCollisionRecs(dinoRect, obsRect)){
                    PlaySound(overSound);
                    gameState = GAME_OVER;
                  
                }

                if(obstacles[i].position.x > screenWidth){
                    score+=10;
                    obstacles.erase(obstacles.begin()+i);
                    i--;
                    continue;
                }
                
                DrawTexture(obstacles[i].texture, obstacles[i].position.x, obstacles[i].position.y, WHITE);
            }
            DrawTexture(dino.frames[dino.currentFrame],(int)dino.position.x,(int)dino.position.y,WHITE);
            DrawTexture(groundTex,groundX,groundY,WHITE);
            DrawTexture(groundTex,groundX-screenWidth,groundY,WHITE);
            DrawText(TextFormat("score:%i", score),20,20,40,DARKGRAY);
            
     }
     else if(gameState == GAME_OVER){
                 DrawText("LMAO,even a braindead monkey could play better", 3, 250, 40, RED);
                 DrawText("Press R to Restart", 375, 370, 30, ORANGE);
                 DrawText("Press Q to Quit", 380, 450, 30, ORANGE);
                 StopMusicStream(bgMusic);
                 
                  if (IsKeyPressed(KEY_Q)) {
                    quitMessageTimer = GetTime();
                    }

                  if(GetTime() - quitMessageTimer <=2.0){
                    DrawText("bruh just close the window", 250, 500, 40, DARKGRAY);
                  }

                  if (IsKeyPressed(KEY_R)) {
                  //reset 
                    obstacles.clear();
                    dino.position.y = groundY - dino.frames[0].height;
                    dino.isJumping = false;
                    dino.speedY = 0;
                    spawntimer = 0;
                    groundX = 0;
                    cloudX = 0;
                    score = 0;
                    gameState = MENU;  
                    quitMessageTimer = 0.0;
                    
                 
                }
                    
        }

      EndDrawing();
    }
    UnloadSound(overSound);
    UnloadMusicStream(bgMusic);
   CloseAudioDevice();
    CloseWindow();

     for (int i = 0; i < dino.frameCount; i++) {
        UnloadTexture(dino.frames[i]);
    }
}

