#include "Game.hpp"
#include  <math.h>
#include <cstring>
// Gorillas Stage 1 - (c) zom - zom.0783_48758
// NOTE: Arabic/Discord text rendering needs a font texture; bars below mark its place.
// Do NOT claim text is rendered until font atlas is added.
static const char* VS="attribute vec3 p;attribute vec3 c;varying vec3 v;uniform mat4 m;"
"void main(){v=c;gl_Position=m*vec4(p,1.0);}";
static const char* FS="precision mediump float;varying vec3 v;void main(){gl_FragColor=vec4(v,1.0);}";
static GLuint sh(GLenum t,const char*s){GLuint x=glCreateShader(t);glShaderSource(x,1,&s,0);glCompileShader(x);return x;}
static void ident(float*m){memset(m,0,64);m[0]=m[5]=m[10]=m[15]=1;}
static void mul(float*o,const float*a,const float*b){float r[16]={0};for(int i=0;i<4;i++)for(int j=0;j<4;j++)for(int k=0;k<4;k++)r[j*4+i]+=a[k*4+i]*b[j*4+k];memcpy(o,r,64);}
bool Game::Init(int w,int h){W=w;H=h;prog=glCreateProgram();glAttachShader(prog,sh(GL_VERTEX_SHADER,VS));glAttachShader(prog,sh(GL_FRAGMENT_SHADER,FS));glLinkProgram(prog);glGenBuffers(1,&vbo);glEnable(GL_DEPTH_TEST);return true;}
void Game::Update(float dt,float lx,float ly,float rx,float ry,bool cross,bool circle,bool square,bool l1,bool startPressed){
 t+=dt;
 if(screen==0){ if(t>2.5f||(cross&&!prevCross)){screen=1;t=0;} }
 else if(screen==1){ if(t>2.0f||(cross&&!prevCross)){screen=2;t=0;} }
 else if(screen==2){
   if(ly>0.6f)menuSel=(menuSel+1)%4; if(ly<-0.6f)menuSel=(menuSel+3)%4;
   if(cross&&!prevCross&&menuSel==0)screen=3;
 } else {
   yaw+=rx*2.2f*dt; pitch+=ry*1.6f*dt; if(pitch>1.2f)pitch=1.2f; if(pitch<-0.4f)pitch=-0.4f;
   sitting=circle; lying=square;
   float sp=l1?8.0f:4.5f; if(sitting||lying)sp=0;
   float s=sinf(yaw),c=cosf(yaw);
   float mx=(lx*c - ly*s), mz=(-lx*s - ly*c);
   float len=sqrtf(mx*mx+mz*mz); bool moving=len>0.15f;
   // simple wall at z=-2 (building front): push into it = climb
   climbing=false;
   if(moving&&pos.z<=-1.2f&&mz<0&&pos.y<7.0f){climbing=true;pos.y+=3.0f*dt;walk+=dt*8;}
   else if(moving){pos.x+=mx*sp*dt;pos.z+=mz*sp*dt;walk+=dt*(l1?13:9);}
   if(pos.x>18)pos.x=18; if(pos.x<-18)pos.x=-18; if(pos.z>18)pos.z=18; if(pos.z<-1.2f&&pos.y<0.1f)pos.z=-1.2f;
   if(cross&&!prevCross&&grounded&&!sitting&&!lying){vy=7.5f;grounded=false;}
   if(!climbing){vy-=20*dt;pos.y+=vy*dt;if(pos.y<=0){pos.y=0;vy=0;grounded=true;}}
   if(startPressed&&!prevStart)screen=2;
 }
 prevCross=cross; prevStart=startPressed;
}
void Game::DrawBox(Vec3 ctr,Vec3 sz,Vec3 col,float rotY,float rotX){
 // unit cube, 36 verts, pos+color interleaved built per draw (stage1 simplicity)
 static const float cube[]={-1,-1,-1, 1,-1,-1, 1,1,-1, -1,-1,-1, 1,1,-1, -1,1,-1,
  -1,-1,1, -1,1,1, 1,1,1, -1,-1,1, 1,1,1, 1,-1,1,
  -1,-1,-1, -1,1,-1, -1,1,1, -1,-1,-1, -1,1,1, -1,-1,1,
  1,-1,-1, 1,-1,1, 1,1,1, 1,-1,-1, 1,1,1, 1,1,-1,
  -1,1,-1, 1,1,-1, 1,1,1, -1,1,-1, 1,1,1, -1,1,1,
  -1,-1,-1, -1,-1,1, 1,-1,1, -1,-1,-1, 1,-1,1, 1,-1,-1};
 float data[36*6];
 for(int i=0;i<36;i++){data[i*6]=cube[i*3]*sz.x*0.5f;data[i*6+1]=cube[i*3+1]*sz.y*0.5f;data[i*6+2]=cube[i*3+2]*sz.z*0.5f;
  float shade=0.75f+0.25f*((i/6)%3)/2.0f;data[i*6+3]=col.x*shade;data[i*6+4]=col.y*shade;data[i*6+5]=col.z*shade;}
 float proj[16],view[16],model[16],tmp[16],mvp[16];ident(proj);ident(view);ident(model);
 float f=1.0f/tanf(0.6f),asp=(float)W/H,n=0.1f,fa=200;
 proj[0]=f/asp;proj[5]=f;proj[10]=(fa+n)/(n-fa);proj[11]=-1;proj[14]=2*fa*n/(n-fa);proj[15]=0;
 if(screen<3){ // 2D-ish screens: camera fixed
   view[14]=-10;
 } else {
   float cx=pos.x-sinf(yaw)*cosf(pitch)*9, cy=pos.y+3+sinf(pitch)*9, cz=pos.z+cosf(yaw)*cosf(pitch)*9;
   // simple lookAt
   Vec3 eye{cx,cy,cz}, at{pos.x,pos.y+1.5f,pos.z};
   Vec3 fw{at.x-eye.x,at.y-eye.y,at.z-eye.z}; float fl=sqrtf(fw.x*fw.x+fw.y*fw.y+fw.z*fw.z);fw.x/=fl;fw.y/=fl;fw.z/=fl;
   Vec3 rt{fw.z,0,-fw.x}; float rl=sqrtf(rt.x*rt.x+rt.z*rt.z)+0.0001f;rt.x/=rl;rt.z/=rl;
   Vec3 up{rt.y*fw.z-rt.z*fw.y,rt.z*fw.x-rt.x*fw.z,rt.x*fw.y-rt.y*fw.x};
   view[0]=rt.x;view[4]=rt.y;view[8]=rt.z;view[1]=up.x;view[5]=up.y;view[9]=up.z;view[2]=-fw.x;view[6]=-fw.y;view[10]=-fw.z;
   view[12]=-(rt.x*eye.x+rt.y*eye.y+rt.z*eye.z);view[13]=-(up.x*eye.x+up.y*eye.y+up.z*eye.z);view[14]=(fw.x*eye.x+fw.y*eye.y+fw.z*eye.z);
 }
 float cy=cosf(rotY),sy=sinf(rotY),cx2=cosf(rotX),sx=sinf(rotX);
 model[0]=cy;model[2]=-sy;model[8]=sy;model[10]=cy;
 float rxm[16];ident(rxm);rxm[5]=cx2;rxm[6]=sx;rxm[9]=-sx;rxm[10]=cx2;mul(tmp,model,rxm);memcpy(model,tmp,64);
 model[12]=ctr.x;model[13]=ctr.y;model[14]=ctr.z;
 mul(tmp,view,model);mul(mvp,proj,tmp);
 glUseProgram(prog);glUniformMatrix4fv(glGetUniformLocation(prog,"m"),1,GL_FALSE,mvp);
 glBindBuffer(GL_ARRAY_BUFFER,vbo);glBufferData(GL_ARRAY_BUFFER,sizeof(data),data,GL_DYNAMIC_DRAW);
 GLint pa=glGetAttribLocation(prog,"p"),ca=glGetAttribLocation(prog,"c");
 glEnableVertexAttribArray(pa);glEnableVertexAttribArray(ca);
 glVertexAttribPointer(pa,3,GL_FLOAT,GL_FALSE,24,(void*)0);glVertexAttribPointer(ca,3,GL_FLOAT,GL_FALSE,24,(void*)12);
 glDrawArrays(GL_TRIANGLES,0,36);
}
void Game::DrawTextBar(float y,float w,Vec3 col){DrawBox({0,y,0},{w,0.35f,0.1f},col);}
void Game::DrawGorilla(Vec3 p,float sc,Vec3 col,bool moving){
 float sw=moving?sinf(walk)*0.7f:0;
 float base=p.y+(lying?0.45f:(sitting?0.7f:1.0f))*sc;
 float tilt=lying?1.35f:0;
 DrawBox({p.x,base,p.z},{1.1f*sc,1.2f*sc,0.8f*sc},col,yaw,tilt); // body
 DrawBox({p.x,base+0.95f*sc,p.z},{0.7f*sc,0.65f*sc,0.65f*sc},col,yaw,tilt); // head
 Vec3 dark{col.x*0.55f,col.y*0.55f,col.z*0.7f};
 float s=sinf(yaw),c=cosf(yaw);
 // arms swing opposite legs
 DrawBox({p.x-c*0.75f*sc,base,p.z+s*0.75f*sc},{0.35f*sc,1.15f*sc,0.35f*sc},dark,yaw,sw);
 DrawBox({p.x+c*0.75f*sc,base,p.z-s*0.75f*sc},{0.35f*sc,1.15f*sc,0.35f*sc},dark,yaw,-sw);
 if(!sitting&&!lying){
  DrawBox({p.x-c*0.35f*sc,p.y+0.45f*sc,p.z+s*0.35f*sc},{0.4f*sc,0.9f*sc,0.4f*sc},dark,yaw,-sw);
  DrawBox({p.x+c*0.35f*sc,p.y+0.45f*sc,p.z-s*0.35f*sc},{0.4f*sc,0.9f*sc,0.4f*sc},dark,yaw,sw);
 }
}
void Game::Render(){
 glViewport(0,0,W,H);
 if(screen==0){glClearColor(0.02f,0.02f,0.05f,1);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
   DrawTextBar(0.6f,3.2f,{1,1,1});DrawTextBar(-0.2f,4.2f,{0.35f,0.4f,1});return;}
 if(screen==1){glClearColor(0.1f,0.55f,1,1);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
   DrawBox({0,-0.5f,0},{7,5,0.2f},{0.85f,0.8f,0.7f});DrawGorilla({0,2.2f,0.5f},1.1f,{0.05f,0.25f,0.95f},false);return;}
 if(screen==2){glClearColor(0.05f,0.35f,0.15f,1);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
   for(int i=0;i<4;i++)DrawTextBar(1.8f-i*1.1f,i==menuSel?4.6f:3.6f,i==menuSel?Vec3{1,0.8f,0.1f}:Vec3{1,1,1});return;}
 glClearColor(0.35f,0.7f,1,1);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
 DrawBox({0,-0.25f,0},{44,0.5f,44},{0.15f,0.75f,0.2f}); // grass
 // buildings
 DrawBox({0,3.5f,-6},{12,7,8},{0.85f,0.8f,0.7f});
 DrawBox({-13,5,-8},{8,10,8},{0.75f,0.72f,0.68f});
 DrawBox({13,4,-9},{9,8,8},{0.8f,0.65f,0.45f});
 DrawBox({-11,3,8},{7,6,7},{0.7f,0.75f,0.85f});
 // windows on main building
 for(int i=-2;i<=2;i++)for(int j=0;j<3;j++)DrawBox({i*2.2f,1.8f+j*2.0f,-1.95f},{1.3f,1.2f,0.1f},{0.15f,0.35f,0.6f});
 // trees
 float tx[]={-7,7,-16,16,5}; float tz[]={4,6,-2,3,12};
 for(int i=0;i<5;i++){DrawBox({tx[i],1,tz[i]},{0.5f,2,0.5f},{0.4f,0.25f,0.1f});
   DrawBox({tx[i],3,tz[i]},{2.4f,2.4f,2.4f},{0.05f,0.55f,0.15f});}
 bool moving=(walk>0);
 DrawGorilla(pos,1.0f,{0.05f,0.25f,0.95f},moving);
}
