#pragma once

#include "Core/Application.h"
#include "Core/Math/Vector2.h"
#include "Core/Math/Random.h"
#include "Graphics/Color.h"
#include <vector>
#include <string>

namespace nkentseu {

    class DemoRandomWalk : public Application {
        public:
            enum class WalkerType {
                Traditional,
                RightBiased,
                Gaussian,
                Perlin
            };
            
            struct Walker {
                math::Vector2 position;
                //modif
                struct walk
                {
                    math::Vector2 pos;
                    int frequence;
                };
                std::vector<walk> data;
                
                
                Walker() : position(0, 0) {}

                void Show(DemoRandomWalk& demo) {
                    demo.NoStroke();
                    demo.Fill(graphics::Color::Blue);
                    demo.Circle(position, 2);
                }
                

//mofif         
                void afficherHisto(const std::vector<walk>& data){
                    std::cout<<"\n === HISTOGRAMME DES FREQUNCE ==="<<std::endl;
                    for(const auto &entry : data){
                        std::cout<<"("<<entry.pos.x<<","<<entry.pos.y<<") : ";
                        for(int i=0;i<entry.frequence;i++){
                            std::cout<<"#";
                        }
                        std::cout<<"("<<entry.frequence<<")"<<std::endl;
                    }
                    std::cout<<"======================================="<<std::endl;
                }
                void ajouter_position(std::vector<walk>& data,float x,float y){
                    bool exist = false;
                    for(auto &entry : data){
                        if(entry.pos.x && entry.pos.y == y){
                            entry.frequence++;
                            exist = true;
                        }
                    }
                    if(!exist){
                        data.push_back({{x,y},1});
                    }
                    afficherHisto(data);
                }
                void Step() {
                    int choice = math::Random::Range<int>(0, 7);

                    float r = math::Random::Value();
                    if(r<0.5f){
                        //prendre la position du curseur 
                        float a, b;
                        SDL_GetMouseState(&a, &b);
                        math::Vector2 curseur;
                        curseur.x = a;
                        curseur.y = b;
                        float r2 = math::Random::Value();
                        if(r2<0.5f){
                        if(position.x < curseur.x){
                            position.x++;
                        }else{
                            position.x--;
                        }}else{
                            if(position.y < curseur.y){
                                position.y++;
                            }else{
                                position.y--;
                            }
                        }

                    }else{
                    if (choice == 0) {
                        position.x++;
                    } else if (choice == 1) {
                        position.x--;
                    } else if (choice == 2) {
                        position.y++;
                    } else if(choice == 3){
                        position.x++;
                        position.y--;
                    }else if(choice == 4){
                        position.x++;
                        position.y++;
                    }else if(choice == 5){
                        position.x--;
                        position.y++;
                    }else if(choice == 6){
                        position.y--;
                        position.x--;
                    }else{
                        position.y--;
                    }
                }
                //ajouter_position(data,position.x,position.y);
            }
            };
            
        private:
            std::vector<Walker> walkers;
            Walker walker;
            WalkerType currentType = WalkerType::Traditional;
            float stepSize = 2.0f;
            int walkerCount = 50;
            bool showTrail = true;
            float noiseIncrement = 0.01f;
            
        public:
            DemoRandomWalk(const ApplicationProperties& props);
            
        protected:
            void Setup() override;
            void Update(float deltaTime) override;
            void Draw() override;
            void ProcessCommandLineArgs(const std::vector<std::string>& args);
            
        private:
            void DrawInfo();
    };

} // namespace nkentseu