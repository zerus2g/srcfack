
#include "ext.h"
#include <vector>
#include <cmath>
#define HOOKAF(ret, func, ...) \
    ret (*old_##func)(__VA_ARGS__); \
    ret hook_##func(__VA_ARGS__)

#define FIELDFUNCTION(type, object, offset) *(type *)((uint64_t) object + offset)

#define const_field(type, object, offset) *reinterpret_cast<type*>(reinterpret_cast<uintptr_t>(object) + offset)

std::vector<void*>players;

// ObscuredInt struct for CodeStage Anti-Cheat
struct ObscuredInt{
int key; 
int hidden; 
bool inited; int fakeValue; 
bool fakeValueActive;
int get(){
 return hidden ^ key;
}
void set(uintptr_t loc, int val){
*(int *)(loc + 0x4) = val ^ key;
}
};

struct ACTkByte4{
int b1;
int b2;
int b3;
int b4;

};

struct ObscuredFloat{
int key;
int hidden;
ACTkByte4 hiddenValueOld;
bool inited;
int fakeValue;
int fakeValueActive;
union intfloat{
int i;
float f;
};
float get(){
intfloat IF; intfloat IF2;
IF.f = hidden; IF2.i = IF.i ^ key; 
return IF2.f;
}
void set(uintptr_t loc, float value){
intfloat IF; intfloat IF2;
IF.f = value; IF2.i = IF.i ^ key;
*(float *)(loc + 0x4) = IF2.f;
}
};

struct Vars_t{
bool ProcessPlayers, Speedhack;
float iIndex;
bool Lines;
bool OutOfScreen;
bool Radar;
bool NoDelay;
bool Box;
bool InfiniteAmmo;
bool GodMode;
bool RapidFire;
float SpeedMultiplier = 2.0f; // Default x2 speed
bool SuperJump;
float JumpMultiplier = 2.0f;
bool NoGravity;
bool SilentAim;
bool TeleKill;
bool SpamChat;
bool InfiniteGrenade;
bool AntiPolymorph;
float PropSize = 1.0f;
float MySize = 1.0f;
}Vars;



class game_sdk_t{

public:
void init();
monoArray<void*>* (*find_objects)(void*);
void*(*get_type)(monoString*);
Vector3(*position)(void*);
Vector3(*forward)(void*);
Quaternion(*rotation)(void*);
void*(*transform)(void*);
Vector3(*world_to_viewport)(void*, Vector3);
int(*gun_get_ammo)(void*); // Gun.get_Ammo()
void(*gun_set_ammo)(void*, int); // Gun.set_Ammo(int)
int(*gun_get_ammo_capacity)(void*); // Gun.get_AmmoCapacity()
void(*set_position)(void*, Vector3); // Transform.set_position(Vector3)
Vector3(*get_forward)(void*); // Transform.get_forward()
void(*send_chat)(void*, monoString*); // ChatSender.SendTextMessage
void*(*get_gameObject)(void*);
int(*get_layer)(void*);
void(*set_localScale)(void*, Vector3);
Vector3(*get_localScale)(void*);
void(*destroy)(void*);
};
game_sdk_t* game_sdk = new game_sdk_t();

void game_sdk_t::init(){

this->get_type = (void* (*)(monoString*))getRealOffset(ENCRYPTOFFSET("0x31974E4"));
this->find_objects = (monoArray<void*>* (*)(void*))getRealOffset(ENCRYPTOFFSET("0x3D1F724"));
this->position = (Vector3 (*)(void*))getRealOffset(ENCRYPTOFFSET("0x3D273E4"));
this->transform = (void* (*)(void*))getRealOffset(ENCRYPTOFFSET("0x3D16950"));
this->world_to_viewport = (Vector3 (*)(void*, Vector3))getRealOffset(ENCRYPTOFFSET("0x3CE46EC"));
this->gun_get_ammo = (int (*)(void*))getRealOffset(ENCRYPTOFFSET("0x1DF9EA0")); // Gun.get_Ammo RVA
this->gun_set_ammo = (void (*)(void*, int))getRealOffset(ENCRYPTOFFSET("0x1DF9F30")); // Gun.set_Ammo RVA
this->gun_get_ammo_capacity = (int (*)(void*))getRealOffset(ENCRYPTOFFSET("0x1DF9FB8")); // Gun.get_AmmoCapacity RVA
this->set_position = (void (*)(void*, Vector3))getRealOffset(ENCRYPTOFFSET("0x3D274AC")); // Transform.set_position
this->get_forward = (Vector3 (*)(void*))getRealOffset(ENCRYPTOFFSET("0x3D27B74")); // Transform.get_forward
this->send_chat = (void (*)(void*, monoString*))getRealOffset(ENCRYPTOFFSET("0x1E3FCF0")); // ChatSender.SendTextMessage
this->get_gameObject = (void* (*)(void*))getRealOffset(ENCRYPTOFFSET("0x3D169A0"));
this->get_layer = (int (*)(void*))getRealOffset(ENCRYPTOFFSET("0x3D19AFC"));
this->set_localScale = (void (*)(void*, Vector3))getRealOffset(ENCRYPTOFFSET("0x3D27EEC"));
this->get_localScale = (Vector3 (*)(void*))getRealOffset(ENCRYPTOFFSET("0x3D27E24"));
this->destroy = (void (*)(void*))getRealOffset(ENCRYPTOFFSET("0x3D1F558")); // Object.Destroy(obj)

}

void* GetCurrentCamera() {
    static auto gameCameraType = game_sdk->get_type(il2cpp_string_new("ThirdPersonCamera,Assembly-CSharp"));
    const auto& cameras = game_sdk->find_objects(gameCameraType);
    if(cameras && cameras->getCapacity() > 0) {
        void* gameCameraObj = cameras->getPointer()[0];
        if(gameCameraObj) {
            void* cameraPtr = *(void**)((uint64_t)gameCameraObj + 0x48);
            if(cameraPtr) return cameraPtr;
        }
    }
    return nullptr;
}

namespace Camera$$WorldToScreen {
    ImVec2 Regular(Vector3 pos) {
        auto cam = GetCurrentCamera();
        if(!cam) return {0,0};

        Vector3 worldPoint = game_sdk->world_to_viewport(cam, pos);
        Vector3 location;
        int ScreenWidth = ImGui::GetIO().DisplaySize.x;
        int ScreenHeight = ImGui::GetIO().DisplaySize.y;
        location.x = ScreenWidth * worldPoint.x;
        location.y = ScreenHeight - worldPoint.y * ScreenHeight;
        location.z = worldPoint.z;
        return {location.x, location.y};
    }
    
    ImVec2 Checker(Vector3 pos, bool &checker) {
        auto cam = GetCurrentCamera();
        if(!cam) return {0,0};
        
        Vector3 worldPoint = game_sdk->world_to_viewport(cam, pos);
        Vector3 location;
        int ScreenWidth = ImGui::GetIO().DisplaySize.x;
        int ScreenHeight = ImGui::GetIO().DisplaySize.y;
        location.x = ScreenWidth * worldPoint.x;
        location.y = ScreenHeight - worldPoint.y * ScreenHeight;
        location.z = worldPoint.z;
        checker = location.z > 1;
        return {location.x, location.y};
    }
}


void get_players(){
    if(!Vars.ProcessPlayers) return;
    
    ImDrawList* draw_list = ImGui::GetBackgroundDrawList();
    
    static auto hunterType = game_sdk->get_type(il2cpp_string_new("Hunter,Assembly-CSharp"));
    const auto& hunters = game_sdk->find_objects(hunterType);
    
    static auto propType = game_sdk->get_type(il2cpp_string_new("Prop,Assembly-CSharp"));
    const auto& props = game_sdk->find_objects(propType);
    
    // Detect Team
    bool amIHunter = false;
    bool amIProp = false;
    
    if(hunters && hunters->getCapacity() > 0) {
        for(const auto& h : hunters->toCPPlist()) {
            if(!h) continue;
            void* m = *(void**)((uint64_t)h + 0x88);
            if(m && *(bool*)((uint64_t)m + 0x88)) { amIHunter = true; break; }
        }
    }
    
    if(!amIHunter && props && props->getCapacity() > 0) {
        for(const auto& p : props->toCPPlist()) {
            if(!p) continue;
            void* m = *(void**)((uint64_t)p + 0xE0);
            if(m && *(bool*)((uint64_t)m + 0x88)) { amIProp = true; break; }
        }
    }
    if(!amIHunter && hunters && hunters->getCapacity() > 0) {
        for(const auto& target : hunters->toCPPlist()){
            if(!target) continue;
            void* movement = *(void**)((uint64_t)target + 0x88);
            if(movement && *(bool*)((uint64_t)movement + 0x88)) continue;
            
            Vector3 target_pos = game_sdk->position(game_sdk->transform(target));
            bool onScreen = false;
            ImVec2 target_vec2 = Camera$$WorldToScreen::Checker(target_pos, onScreen);
            
            if(onScreen){
                if(Vars.Lines){
                    draw_list->AddLine(ImVec2(ImGui::GetIO().DisplaySize.x/2, 0), target_vec2, ImColor(255,0,0)); // Red for Hunter
                }
                if(Vars.Box){
                    draw_list->AddCircle(target_vec2, 20.0f, ImColor(255,0,0), 12, 2.0f);
                }
            }
        }
    }
    if(props && props->getCapacity() > 0) {
        for(const auto& target : props->toCPPlist()){
            if(!target) continue;
            void* movement = *(void**)((uint64_t)target + 0xE0);
            if(movement && *(bool*)((uint64_t)movement + 0x88)) continue;
            Vector3 target_pos = game_sdk->position(game_sdk->transform(target));
            bool onScreen = false;
            ImVec2 target_vec2 = Camera$$WorldToScreen::Checker(target_pos, onScreen);
            if(onScreen){
                if(Vars.Lines){
                    draw_list->AddLine(ImVec2(ImGui::GetIO().DisplaySize.x/2, 0), target_vec2, ImColor(0,255,0)); // Green for Prop
                }
                if(Vars.Box){
                    draw_list->AddCircle(target_vec2, 20.0f, ImColor(0,255,0), 12, 2.0f);
                }

            }
        }
    }
}

void apply_infinite_ammo() {
    if(!Vars.InfiniteAmmo) return;
    static auto gunType = game_sdk->get_type(il2cpp_string_new("Gun,Assembly-CSharp"));
    const auto& guns = game_sdk->find_objects(gunType);
    if(!guns || guns->getCapacity() == 0) return;
    
    for(const auto& gun : guns->toCPPlist()) {
        if(!gun) continue;
        
        ObscuredInt* ammoCapacity = (ObscuredInt*)((uint64_t)gun + 0x40);
        int maxAmmo = ammoCapacity->get();
        
        ObscuredInt* ammo = (ObscuredInt*)((uint64_t)gun + 0x74);
        ammo->set((uintptr_t)ammo, maxAmmo);
        ammo->fakeValue = maxAmmo;
    }
}



void apply_godmode() {
    if(!Vars.GodMode) return;
    
    static auto hunterType = game_sdk->get_type(il2cpp_string_new("Hunter,Assembly-CSharp"));
    const auto& hunters = game_sdk->find_objects(hunterType);
    
    if(hunters && hunters->getCapacity() > 0) {
        for(const auto& hunter : hunters->toCPPlist()) {
            if(!hunter) continue;
            
            void* movement = *(void**)((uint64_t)hunter + 0x88);
            if(!movement) continue;
            
            bool isMine = *(bool*)((uint64_t)movement + 0x88);
            
            if(isMine) {
                *(bool*)((uint64_t)hunter + 0xF1) = true;
            }
        }
    }
    
    static auto propType = game_sdk->get_type(il2cpp_string_new("Prop,Assembly-CSharp"));
    const auto& props = game_sdk->find_objects(propType);
    
    if(props && props->getCapacity() > 0) {
        for(const auto& prop : props->toCPPlist()) {
            if(!prop) continue;
            void* movement = *(void**)((uint64_t)prop + 0xE0);
            if(!movement) continue;
            
            bool isMine = *(bool*)((uint64_t)movement + 0x88);
            
            if(isMine) {
                *(bool*)((uint64_t)prop + 0x160) = true;
            }
        }
    }
}


void apply_rapid_fire() {
    if(!Vars.RapidFire) return;

    static auto gunType = game_sdk->get_type(il2cpp_string_new("Gun,Assembly-CSharp"));
    const auto& guns = game_sdk->find_objects(gunType);
    
    if(!guns || guns->getCapacity() == 0) return;
    
    for(const auto& gun : guns->toCPPlist()) {
        if(!gun) continue;
        
        *(float*)((uint64_t)gun + 0x70) = 0.0f;
    }
}

void apply_speed_hack() {
    if(!Vars.Speedhack) return;
    
    static auto loopType = game_sdk->get_type(il2cpp_string_new("PlayerMovement,Assembly-CSharp"));
    const auto& movements = game_sdk->find_objects(loopType);
    
    if(!movements || movements->getCapacity() == 0) return;
    
    for(const auto& movement : movements->toCPPlist()) {
        if(!movement) continue;
        
        bool isMine = *(bool*)((uint64_t)movement + 0x88);
        
        if(isMine) {
            *(float*)((uint64_t)movement + 0xFC) = Vars.SpeedMultiplier;
        }
    }
}

void apply_super_jump() {
    if(!Vars.SuperJump) return;
    
    static auto loopType = game_sdk->get_type(il2cpp_string_new("PlayerMovement,Assembly-CSharp"));
    const auto& movements = game_sdk->find_objects(loopType);
    
    if(!movements || movements->getCapacity() == 0) return;
    
    for(const auto& movement : movements->toCPPlist()) {
        if(!movement) continue;
        
        bool isMine = *(bool*)((uint64_t)movement + 0x88);
        
        if(isMine) {
            *(float*)((uint64_t)movement + 0x100) = Vars.JumpMultiplier;
        }
    }
}

void apply_no_gravity() {
    if(!Vars.NoGravity) return;

    static auto loopType = game_sdk->get_type(il2cpp_string_new("PlayerMovement,Assembly-CSharp"));
    const auto& movements = game_sdk->find_objects(loopType);
    
    if(!movements || movements->getCapacity() == 0) return;
    
    for(const auto& movement : movements->toCPPlist()) {
        if(!movement) continue;
        
        bool isMine = *(bool*)((uint64_t)movement + 0x88);
        
        if(isMine) {
            ObscuredFloat* gravity = (ObscuredFloat*)((uint64_t)movement + 0x60);
            gravity->set((uintptr_t)gravity, 0.0f);
            *(float*)((uint64_t)gravity + 0x14) = 0.0f;
        }
    }
}

void apply_silent_aim() {
    if(!Vars.SilentAim) return;
    if(Vars.TeleKill) return;
    void* cam = GetCurrentCamera();
    if(!cam) return;
    void* camTransform = game_sdk->transform(cam);
    if(!camTransform) return;
    Vector3 camPos = game_sdk->position(camTransform);
    Vector3 camForward = game_sdk->get_forward(camTransform);
    Vector3 magnetPos;
    magnetPos.x = camPos.x + camForward.x * 3.0f;
    magnetPos.y = camPos.y + camForward.y * 3.0f;
    magnetPos.z = camPos.z + camForward.z * 3.0f;
    bool amIHunter = false;
    bool amIProp = false;
    static auto hunterType = game_sdk->get_type(il2cpp_string_new("Hunter,Assembly-CSharp"));
    const auto& hunters = game_sdk->find_objects(hunterType);
    if(hunters && hunters->getCapacity() > 0) {
        for(const auto& h : hunters->toCPPlist()) {
            if(!h) continue;
            void* m = *(void**)((uint64_t)h + 0x88);
            if(m && *(bool*)((uint64_t)m + 0x88)) { amIHunter = true; break; }
        }
    }
    static auto propType = game_sdk->get_type(il2cpp_string_new("Prop,Assembly-CSharp"));
    const auto& props = game_sdk->find_objects(propType);
    if(!amIHunter && props && props->getCapacity() > 0) {
        for(const auto& p : props->toCPPlist()) {
            if(!p) continue;
            void* m = *(void**)((uint64_t)p + 0xE0);
            if(m && *(bool*)((uint64_t)m + 0x88)) { amIProp = true; break; }
        }
    }
    if(amIHunter && props && props->getCapacity() > 0) {
        for(const auto& prop : props->toCPPlist()) {
            if(!prop) continue;
            void* movement = *(void**)((uint64_t)prop + 0xE0);
            if(movement && *(bool*)((uint64_t)movement + 0x88)) continue;
            
            game_sdk->set_position(game_sdk->transform(prop), magnetPos);
        }
    }
    if(amIProp && hunters && hunters->getCapacity() > 0) {
        for(const auto& hunter : hunters->toCPPlist()) {
            if(!hunter) continue;
            void* movement = *(void**)((uint64_t)hunter + 0x88);
            if(movement && *(bool*)((uint64_t)movement + 0x88)) continue;
            
            game_sdk->set_position(game_sdk->transform(hunter), magnetPos);
        }
    }
}

void apply_telekill() {
    if(!Vars.TeleKill) return;
    void* localHunter = nullptr;
    static auto hunterType = game_sdk->get_type(il2cpp_string_new("Hunter,Assembly-CSharp"));
    const auto& hunters = game_sdk->find_objects(hunterType);
    if(hunters && hunters->getCapacity() > 0) {
        for(const auto& hunter : hunters->toCPPlist()) {
            if(!hunter) continue;
            void* movement = *(void**)((uint64_t)hunter + 0x88);
            if(movement && *(bool*)((uint64_t)movement + 0x88)) {
                localHunter = hunter;
                break;
            }
        }
    }
    
    if(!localHunter) return;
    static auto propType = game_sdk->get_type(il2cpp_string_new("Prop,Assembly-CSharp"));
    const auto& props = game_sdk->find_objects(propType);
    if(props && props->getCapacity() > 0) {
        for(const auto& prop : props->toCPPlist()) {
            if(!prop) continue;
            void* propTransform = game_sdk->transform(prop);
            Vector3 propPos = game_sdk->position(propTransform);
            propPos.y += 1.5f;
            game_sdk->set_position(game_sdk->transform(localHunter), propPos);
            return;
        }
    }
}

void apply_spam_chat() {
    if(!Vars.SpamChat) return;
    static int frame = 0;
    frame++;
    if(frame < 10) return;
    frame = 0;
    
    static auto senderType = game_sdk->get_type(il2cpp_string_new("ChatSender,Assembly-CSharp"));
    const auto& senders = game_sdk->find_objects(senderType);
    
    if(senders && senders->getCapacity() > 0) {
        void* sender = senders->toCPPlist()[0];
        if(sender) {
            void* roomChat = *(void**)((uint64_t)sender + 0x20);
            if(roomChat) {
                void* limits = *(void**)((uint64_t)roomChat + 0x58);
                if(limits) {
                    // Dictionary.count 0x20 (int)
                    *(int*)((uint64_t)limits + 0x20) = 0;
                }
            }
            
            game_sdk->send_chat(sender, il2cpp_string_new("HaoDam GAYYYYYYYYYYYYYYYYYYYYY"));
        }
        }
    }

void bypass_anticheat() {
    static int frame = 0;
    if(frame++ < 60) return; 
    frame = 0;

    const char* detectors[] = {
        "CodeStage.AntiCheat.Detectors.ObscuredCheatingDetector,Assembly-CSharp",
        "CodeStage.AntiCheat.Detectors.SpeedHackDetector,Assembly-CSharp",
        "CodeStage.AntiCheat.Detectors.TimeCheatingDetector,Assembly-CSharp",
        "CodeStage.AntiCheat.Detectors.InjectionDetector,Assembly-CSharp",
        "CodeStage.AntiCheat.Detectors.WallHackDetector,Assembly-CSharp"
    };

    for(int i=0; i<5; i++) {
        void* type = game_sdk->get_type(il2cpp_string_new(detectors[i]));
        if(!type) continue;
        const auto& list = game_sdk->find_objects(type);
        if(list && list->getCapacity() > 0) {
             for(void* obj : list->toCPPlist()) {
                 if(obj) game_sdk->destroy(obj);
             }
         }
    }
}

void apply_hunter_hacks() {
    bypass_anticheat();
    if(!Vars.InfiniteGrenade && !Vars.AntiPolymorph) return;
    if(Vars.InfiniteGrenade) {
        static auto serviceType = game_sdk->get_type(il2cpp_string_new("PlayFabService,Assembly-CSharp"));
        const auto& services = game_sdk->find_objects(serviceType);
        if(services && services->getCapacity() > 0) {
            void* service = services->toCPPlist()[0];
            if(service) {
                void* player = *(void**)((uint64_t)service + 0x98); 
                if(player) {
                    *(int*)((uint64_t)player + 0x50) = 999;
                    *(int*)((uint64_t)player + 0x4C) = 999; 
                }
            }
        }
    }

    static auto hunterType = game_sdk->get_type(il2cpp_string_new("Hunter,Assembly-CSharp"));
    const auto& hunters = game_sdk->find_objects(hunterType);
    if(hunters && hunters->getCapacity() > 0) {
        for(const auto& hunter : hunters->toCPPlist()) {
            if(!hunter) continue;
            void* movement = *(void**)((uint64_t)hunter + 0x88);
            if(!movement || !*(bool*)((uint64_t)movement + 0x88)) continue;
            if(Vars.AntiPolymorph) {
                *(bool*)((uint64_t)hunter + 0xF0) = false;
                ObscuredFloat* duration = (ObscuredFloat*)((uint64_t)hunter + 0x58);
                if(duration) {
                     duration->set((uintptr_t)duration, 0.0f);
                     *(float*)((uint64_t)duration + 0x14) = 0.0f;
                }
                *(void**)((uint64_t)hunter + 0x78) = nullptr;
            }
            if(Vars.InfiniteGrenade) {
                void* shooting = *(void**)((uint64_t)hunter + 0x90);
                if(shooting) {
                    ObscuredFloat* delay = (ObscuredFloat*)((uint64_t)shooting + 0x88);
                    delay->set((uintptr_t)delay, 0.0f);
                    *(float*)((uint64_t)delay + 0x14) = 0.0f;
                }
            }
        }
    }
    
    // HunterControl Hack (Force Enable Ability)
    if(Vars.InfiniteGrenade) {
        static auto ctrlType = game_sdk->get_type(il2cpp_string_new("HunterControl,Assembly-CSharp"));
        const auto& ctrls = game_sdk->find_objects(ctrlType);
        if(ctrls && ctrls->getCapacity() > 0) {
            for(void* ctrl : ctrls->toCPPlist()) {
                if(!ctrl) continue;
                *(bool*)((uint64_t)ctrl + 0x81) = true;
            }
        }
    }
    if(Vars.InfiniteGrenade) {
        static auto rulesType = game_sdk->get_type(il2cpp_string_new("GameRules,Assembly-CSharp"));
        const auto& rules = game_sdk->find_objects(rulesType);
        if(rules && rules->getCapacity() > 0) {
            for(void* rule : rules->toCPPlist()) {
                if(!rule) continue;
                ObscuredInt* cd = (ObscuredInt*)((uint64_t)rule + 0x18);
                *(int*)((uint64_t)cd + 0xC) = 0; // fakeValue = 0
            }
        }
    }
}

void apply_size_hack() {
    // 1. Props Size
    if(Vars.PropSize != 1.0f) {
        static auto propType = game_sdk->get_type(il2cpp_string_new("Prop,Assembly-CSharp"));
        const auto& props = game_sdk->find_objects(propType);
        if(props && props->getCapacity() > 0) {
            for(const auto& p : props->toCPPlist()) {
                if(!p) continue;
                void* t = game_sdk->transform(p);
                Vector3 current = game_sdk->get_localScale(t);
                if(abs(current.x - Vars.PropSize) > 0.01f) {
                     game_sdk->set_localScale(t, {Vars.PropSize, Vars.PropSize, Vars.PropSize});
                }
            }
        }
    }
    
    // 2. My Size
    if(Vars.MySize != 1.0f) {
        static auto hunterType = game_sdk->get_type(il2cpp_string_new("Hunter,Assembly-CSharp"));
        const auto& hunters = game_sdk->find_objects(hunterType);
        if(hunters && hunters->getCapacity() > 0) {
            for(const auto& h : hunters->toCPPlist()) {
                if(!h) continue;
                // isMine check
                void* movement = *(void**)((uint64_t)h + 0x88);
                if(movement && *(bool*)((uint64_t)movement + 0x88)) {
                    void* t = game_sdk->transform(h);
                    Vector3 current = game_sdk->get_localScale(t);
                    if(abs(current.x - Vars.MySize) > 0.01f) {
                         game_sdk->set_localScale(t, {Vars.MySize, Vars.MySize, Vars.MySize});
                    }
                }
            }
        }
    }
}
