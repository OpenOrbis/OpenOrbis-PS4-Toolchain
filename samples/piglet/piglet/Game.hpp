#pragma once
#include <GLES2/gl2.h>
struct Vec3{float x,y,z;};
class Game{
public:
 bool Init(int w,int h);
 void Update(float dt, float lx,float ly,float rx,float ry,
             bool cross,bool circle,bool square,bool l1,bool startPressed);
 void Render();
private:
 int W=1920,H=1080; float t=0; int screen=0; //0 rights 1 cover 2 menu 3 game
 int menuSel=0; bool prevCross=false,prevStart=false;
 Vec3 pos{0,0,6}; float yaw=0,pitch=0.25f,vy=0,walk=0;
 bool grounded=true,sitting=false,lying=false,climbing=false;
 GLuint prog=0,vbo=0;
 void DrawBox(Vec3 c,Vec3 s,Vec3 col,float rotY=0,float rotX=0);
 void DrawGorilla(Vec3 p,float scale,Vec3 col,bool moving);
 void DrawTextBar(float y,float w,Vec3 col); // placeholder bar, text via texture later
};
