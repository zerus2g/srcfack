
#define ScreenWidth  [UIScreen mainScreen].bounds.size.width
#define ScreenHeight [UIScreen mainScreen].bounds.size.height


template <typename T>
inline T clamp(const T& n, const T& lower, const T& upper) {
  return std::max(lower, std::min(n, upper));
}

inline float lerp(float a, float b, float f) {
	return clamp<float>(a + f * (b - a),a > b ? b : a,a > b ? a : b);
}

ImVec2 calcTextSize(std::string text, double scaling) {
  return ImGui::CalcTextSize(text.c_str());
}

inline ImColor collerp(ImColor a, ImColor b, float f) {
  return {a.Value.x + f * (b.Value.x - a.Value.x), a.Value.y + f * (b.Value.y - a.Value.y), a.Value.z + f * (b.Value.z - a.Value.z), a.Value.w + f * (b.Value.w - a.Value.w)};
}


/*

void DrawEsp() {
  if (speedhack) {

PlayerList players = getPlayerList();  
    // PlayerController
   

    
    AddText(false, true, ImVec2(ImGui::GetIO().DisplaySize.x / 2,ImGui::GetIO().DisplaySize.y / 2), ImColor(255,255,255), std::to_string(players.count).c_str());
    for (int i = 0; i < players.count; i++) {
      Player player = players.data[i];   auto playerController = player.address;



      if (GetPlayerTeam(get_photon(playerController)) != localTeam) {


        auto health = GetPlayerHealth(get_photon(playerController));
        
        auto pos = get_Playerposition(get_Playertransform(playerController));

        auto w2sTop = world2screen_i(pos + Vector3(0, 2, 0));
                auto pname = GetNickName(get_photon(playerController));
								std::string names = "null";
								if (pname) names = pname->toCPPString();
								std::transform(names.begin(), names.end(), names.begin(), ::tolower);
								auto playername = names;
								std::string name = names;


				
        Vector3 viewpos = get_position(get_transform(get_camera()));
        

        auto w2sCheck = false;
                
        ImVec2 top_pos(
          world2screen_i(pos + Vector3(0, 1.9f, 0))
        );

        ImVec2 bot_pos(
          world2screen_i(pos + Vector3(0, -0.15f, 0))
        );
                            
        auto pmtXtop = top_pos.x;
        auto pmtXbottom = bot_pos.x;
        if (top_pos.x > bot_pos.x) {
          pmtXtop = bot_pos.x;
          pmtXbottom = top_pos.x;
        }

        world2screen_c(pos + Vector3(0, 0.75f, 0), w2sCheck);

                    
        float positionCalc = fabs((top_pos.y - bot_pos.y) * (0.0092f / 0.019f) / 2);
 
        ImRect rect(
          ImVec2(pmtXtop - positionCalc, top_pos.y),
          ImVec2(pmtXbottom + positionCalc, bot_pos.y)
        );

        int distance_scaling = 1;

        auto hpcolor = collerp(Vars.bESPHealthMin, Vars.bESPHealthMax, (float) health / 100.f);
       
        auto color = visibleCol;

        if (w2sCheck) {
          
          
          if (Vars.bESPBox) {
            if (Vars.bESPOutline) 
              getDrawList()->AddRect(rect.Min, rect.Max, ImColor(0, 0, 0), Vars.bESPRounding, 0, 3);
            getDrawList()->AddRect(rect.Min, rect.Max, ImColor(color), Vars.bESPRounding, 0, 1);
if(filledbox){
auto Colr = ImVec4(color.x,color.y,color.z,0.5f);
getDrawList()->AddRectFilled(rect.Min, rect.Max, ImColor(Colr), Vars.bESPRounding, 0);
}
          }

          if (Vars.bESPHealth) {
            int health_pos(rect.Min.x - 3);
            getDrawList()->AddLine({health_pos, rect.Max.y}, {health_pos, rect.Min.y}, ImColor(0, 0, 0, 160), 2);
            getDrawList()->AddLine({health_pos, rect.Max.y}, {health_pos, lerp(rect.Max.y, rect.Min.y - 1.5, (float)health / 100)}, ImColor(hpcolor), 2);
            if (Vars.bESPOutline) getDrawList()->AddRect({health_pos - 1, rect.Min.y -1.5}, {health_pos + 0.5, rect.Max.y + 1.5}, ImColor(0, 0, 0));
      
          }

if (Lines) {
              if(linern == 0){
            ImGui::GetBackgroundDrawList()->AddLine(
            {ImGui::GetIO().DisplaySize.x / 2, 0}, 
            {rect.GetCenter().x, rect.Min.y}, 
            ImColor(color.x * 255, color.y * 255, color.z * 255, color.w * 255));
              }
              if(linern == 1){
            ImGui::GetBackgroundDrawList()->AddLine(
            {ImGui::GetIO().DisplaySize.x / 2, ImGui::GetIO().DisplaySize.y / 2}, 
            {rect.GetCenter().x, rect.Min.y}, 
            ImColor(color.x * 255, color.y * 255, color.z * 255, color.w * 255));
              }
if(linern == 2){
            ImGui::GetBackgroundDrawList()->AddLine(
            {ImGui::GetIO().DisplaySize.x / 2, ImGui::GetIO().DisplaySize.y}, 
            {rect.GetCenter().x, rect.Max.y}, 
            ImColor(color.x * 255, color.y * 255, color.z * 255, color.w * 255));
              }
          }

          if (espname)
          {

getDrawList()->AddText(ImGui::GetFont(),12,ImVec2(rect.Min.x +((ImGui::CalcTextSize(name.c_str()).x / 2) + 5),rect.Min.y),ImColor(255, 255, 255), name.c_str());          

}
        }
        
      }

    }
  }
}
*/
