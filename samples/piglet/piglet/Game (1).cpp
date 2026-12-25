#include "Game.hpp"
// Gorillas crash test - (c) zom
bool Game::Init(int w,int h){W=w;H=h;return true;}
void Game::Update(float,float,float,float,float,bool,bool,bool,bool,bool){}
void Game::Render(){glClearColor(0.1f,0.2f,0.8f,1.0f);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);}
