//
//  Macros.h
//  ModMenu
//
//  Created by AHMED ALI on 4/2/19.
//  Copyright © 2019 Joey. All rights reserved.
//

#define Dobby(offset, ptr, orig) DobbyHook(reinterpret_cast<void*>(getRealOffset(offset)), reinterpret_cast<void*>(ptr), reinterpret_cast<void**>(&orig))


#import "KittyMemory/writeData.hpp"
#import "KittyMemory/MemoryPatch.hpp"
#include <substrate.h>
#include <mach-o/dyld.h>
#include <dlfcn.h>

// thanks to shmoo for the usefull stuff under this comment.
#define timer(sec) dispatch_after(dispatch_time(DISPATCH_TIME_NOW, sec * NSEC_PER_SEC), dispatch_get_main_queue(), ^
#define HOOK(offset, ptr, orig) MSHookFunction((void *)getRealOffset(offset), (void *)ptr, (void **)&orig)
#define HOOK_NO_ORIG(offset, ptr) MSHookFunction((void *)getRealOffset(offset), (void *)ptr, NULL)
#define HOOKSYM(sym, ptr, org) MSHookFunction((void*)dlsym((void *)RTLD_DEFAULT, sym), (void *)ptr, (void **)&org)
#define HOOKSYM_NO_ORIG(sym, ptr)  MSHookFunction((void*)dlsym((void *)RTLD_DEFAULT, sym), (void *)ptr, NULL)
#define getSym(symName) dlsym((void *)RTLD_DEFAULT, symName)


uint64_t getRealOffset(uint64_t offset)
{
	return KittyMemory::getAbsoluteAddress("UnityFramework", offset);
}

#define HOOKTER(offset, ptr, orig) MSHookFunction((void *)getRealTerSafeOffset(offset), (void *)ptr, (void **)&orig)

uint64_t getRealTerSafeOffset(uint64_t offset)
{
	return KittyMemory::getAbsoluteAddress("tersafe2", offset);
}

void patchOffset(uint64_t offset, std::string hexBytes) {
	MemoryPatch patch = MemoryPatch::createWithHex("UnityFramework", offset, hexBytes);
	if(!patch.isValid()){
		
		return;
	}
	if(!patch.Modify()) {
      
    }
}

namespace x2n_deprecated_api {
	static void* (*run_method)(const void* method, void* obj, void** params, void** exc);
	static const void* (*get_method)(void* klass, const char* name, int argsCount);
	static void* (*get_domain)();
	static const void** (*get_assemblies)(const void* domain, size_t* size);
	static const void* (*get_image)(const void* assembly);
	static const void* (*get_class_type)(void* clazz);
	static void* (*class_with_name)(const void* image, const char* namespaze, const char* name);
	static void* (*unbox)(void* obj);
	static void* (*box)(void* clas, void* data);
	static uintptr_t(*new_object)(const void* klass);
	static void* (*new_array)(void* arrayTypeInfo, size_t length);
	static void* (*get_field_from_name)(void* klass, const char* name);
	static void (*static_field_get_value)(void* field, void* value);

	void initialize() {
    	if (!get_field_from_name)
        	*(void**)(&get_field_from_name) = dlsym(RTLD_DEFAULT, ("il2cpp_class_get_field_from_name"));
    	if (!static_field_get_value)
        	*(void**)(&static_field_get_value) = dlsym(RTLD_DEFAULT, ("il2cpp_field_static_get_value"));
    	if (!run_method)
        	*(void**)(&run_method) = dlsym(RTLD_DEFAULT, ("il2cpp_runtime_invoke"));
    	if (!get_method)
        	*(void**)(&get_method) = dlsym(RTLD_DEFAULT, ("il2cpp_class_get_method_from_name"));
    	if (!get_domain)
        	*(void**)(&get_domain) = dlsym(RTLD_DEFAULT, ("il2cpp_domain_get"));
    	if (!get_assemblies)
        	*(void**)(&get_assemblies) = dlsym(RTLD_DEFAULT, ("il2cpp_domain_get_assemblies"));
    	if (!get_image)
        	*(void**)(&get_image) = dlsym(RTLD_DEFAULT, ("il2cpp_assembly_get_image"));
    	if (!class_with_name)
        	*(void**)(&class_with_name) = dlsym(RTLD_DEFAULT, ("il2cpp_class_from_name"));
    	if (!unbox)
        	*(void**)(&unbox) = dlsym(RTLD_DEFAULT, ("il2cpp_object_unbox"));
    	if (!box)
        	*(void**)(&box) = dlsym(RTLD_DEFAULT, ("il2cpp_value_box"));
    	if (!new_object)
        	*(void**)(&new_object) = dlsym(RTLD_DEFAULT, ("il2cpp_object_new"));
	}

	void* get_class(const char* name_space, const char* type_name) {
    	//initialize();
    	void* domik = get_domain();
    	if (!domik) {
        	return nullptr;
    	}
    	size_t asm_count;
    	const void** all = get_assemblies(domik, &asm_count);

    	for (int i = 0; i < asm_count; i++) {
        	const void* ass = all[i];
        	auto img = get_image(ass); //static const void*
        	if (!img) {
            	continue;
        	}
        	auto klass = class_with_name(img, name_space, type_name);
        	if (klass) {
            	return klass;
        	}
    	}
    	return nullptr;
	}
}
