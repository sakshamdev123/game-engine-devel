#include "mengine/c/mengine.h"
#include "mengine/engine.hpp"
#include <new>
#include <string>
struct mengine_context { mengine::EngineHost host; };
extern "C" uint32_t mengine_abi_version(void){return MENGINE_C_ABI_VERSION;}
extern "C" mengine_status mengine_context_create(const mengine_config_v1* c,mengine_context** out){if(!c||!out||c->struct_size<sizeof(mengine_config_v1)||c->abi_version!=MENGINE_C_ABI_VERSION)return MENGINE_ERROR_INVALID_ARGUMENT;*out=nullptr;auto* p=new(std::nothrow)mengine_context;if(!p)return MENGINE_ERROR_INIT;mengine::EngineConfig cfg; if(c->application_name_utf8)cfg.application_name=c->application_name_utf8;cfg.width=c->width>0?c->width:1280;cfg.height=c->height>0?c->height:720;cfg.create_window=c->create_window!=0;auto r=p->host.initialize(cfg);if(!r){delete p;return MENGINE_ERROR_INIT;}*out=p;return MENGINE_OK;}
extern "C" void mengine_context_destroy(mengine_context* p){delete p;}
