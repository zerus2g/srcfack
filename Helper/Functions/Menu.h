#import "Helper/Functions/Hooks.h"

void InitStyle()
{
	ImGui::StyleColorsClassic();
	auto& Style = ImGui::GetStyle();
}

- (void)drawInMTKView:(MTKView*)view
{
    ImGuiIO& io = ImGui::GetIO();
    io.DisplaySize.x = view.bounds.size.width;
    io.DisplaySize.y = view.bounds.size.height;
    CGFloat framebufferScale = view.window.screen.nativeScale ?: UIScreen.mainScreen.nativeScale;
    io.DisplayFramebufferScale = ImVec2(framebufferScale, framebufferScale);
    io.DeltaTime = 1 / float(view.preferredFramesPerSecond ?: 60);

    
    id<MTLCommandBuffer> commandBuffer = [self.commandQueue commandBuffer];
        static bool show_line = false; 
        if (MenDeal == true) 
        {
            [self.view setUserInteractionEnabled:YES];
        } 
        else if 
        (MenDeal == false) 
        {
           
            [self.view setUserInteractionEnabled:NO];

        }
        MTLRenderPassDescriptor* renderPassDescriptor = view.currentRenderPassDescriptor;
        if (renderPassDescriptor != nil)
        {
            id <MTLRenderCommandEncoder> renderEncoder = [commandBuffer renderCommandEncoderWithDescriptor:renderPassDescriptor];
            [renderEncoder pushDebugGroup:@"ImGui Jane"];

            ImGui_ImplMetal_NewFrame(renderPassDescriptor);
            ImGui::NewFrame();
            
            CGFloat x = (([UIApplication sharedApplication].windows[0].rootViewController.view.frame.size.width) - 360) / 2;
            CGFloat y = (([UIApplication sharedApplication].windows[0].rootViewController.view.frame.size.height) - 320) / 2;
            
            ImGui::SetNextWindowPos(ImVec2(x, y), ImGuiCond_FirstUseEver);
            ImGui::SetNextWindowSize(ImVec2(500.000f, 400.000f), ImGuiCond_Once);

            
            static int selected = 0;
            static int sub_selected = 0;

            
            if (MenDeal == true)
            {
 
				ImGui::Begin("Unity Debug Menu : HaoDam", &MenDeal);

				ImVec2 P1, P2;
				ImDrawList* pDrawList;
				const auto& CurrentWindowPos = ImGui::GetWindowPos();
				const auto& pWindowDrawList = ImGui::GetWindowDrawList();
				const auto& pBackgroundDrawList = ImGui::GetBackgroundDrawList();
				const auto& pForegroundDrawList = ImGui::GetForegroundDrawList();
				if (ImGui::BeginTabBar("CheatTabs")) {
                    if (ImGui::BeginTabItem("Visuals")) {
                        ImGui::Checkbox("Enable ESP", &Vars.ProcessPlayers);    
                        if(Vars.ProcessPlayers) {
                            ImGui::Indent();
                            ImGui::Checkbox("Draw Lines", &Vars.Lines);
                            ImGui::Checkbox("Draw Box", &Vars.Box);
                            ImGui::Unindent();
                        }
                        ImGui::EndTabItem();
                    }
                    
                    if (ImGui::BeginTabItem("Player")) {
                        ImGui::Checkbox("God Mode", &Vars.GodMode);
                        ImGui::Checkbox("Infinite Ammo", &Vars.InfiniteAmmo);
                        ImGui::Checkbox("Rapid Fire", &Vars.RapidFire);
                        ImGui::Checkbox("Infinite Grenade", &Vars.InfiniteGrenade);
                        ImGui::Checkbox("Anti-Polymorph", &Vars.AntiPolymorph);
                        ImGui::EndTabItem();
                    }
                    
                    if (ImGui::BeginTabItem("Movement")) {
                        ImGui::Checkbox("Speed Hack", &Vars.Speedhack);
                        if(Vars.Speedhack) {
                            ImGui::Indent();
                            ImGui::SliderFloat("Speed", &Vars.SpeedMultiplier, 1.0f, 10.0f, "%.1fx");
                            ImGui::Unindent();
                        }
                        
                        ImGui::Checkbox("Super Jump", &Vars.SuperJump);
                        if(Vars.SuperJump) {
                            ImGui::Indent();
                            ImGui::SliderFloat("Jump", &Vars.JumpMultiplier, 1.0f, 10.0f, "%.1fx");
                            ImGui::Unindent();
                        }
                        
                        ImGui::Checkbox("No Gravity", &Vars.NoGravity);
                        ImGui::Checkbox("TeleKill (On Top)", &Vars.TeleKill);
                        ImGui::SliderFloat("My Size", &Vars.MySize, 0.1f, 5.0f);
                        ImGui::SliderFloat("Prop Size", &Vars.PropSize, 0.1f, 5.0f);
                        ImGui::EndTabItem();
                    }
                    
                    if (ImGui::BeginTabItem("Exploits")) {
                        ImGui::Checkbox("Silent Aim", &Vars.SilentAim);
                        ImGui::Checkbox("Spam Chat", &Vars.SpamChat);
                        ImGui::EndTabItem();
                    }
                    
                    ImGui::EndTabBar();
                }
				
				ImGui::End();
			}
            ImDrawList* draw_list = ImGui::GetBackgroundDrawList();
            get_players();
            apply_infinite_ammo();
            apply_godmode();
            apply_rapid_fire();
            apply_speed_hack();
            apply_super_jump();
            apply_no_gravity();
            apply_silent_aim();
            apply_telekill();
            apply_spam_chat();
            apply_hunter_hacks();
            apply_size_hack();
            static bool sdk_initialized = false;
            if(!sdk_initialized) {
                game_sdk->init();
                sdk_initialized = true;
            }
            
            ImGui::Render();
            ImDrawData* draw_data = ImGui::GetDrawData();
            ImGui_ImplMetal_RenderDrawData(draw_data, commandBuffer, renderEncoder);

            [renderEncoder popDebugGroup];
            [renderEncoder endEncoding];

            [commandBuffer presentDrawable:view.currentDrawable];
            
        }
        

        [commandBuffer commit];
          
}