#pragma once
#include "status.h"
bool dashboard_open(void);
void dashboard_close(void);
bool dashboard_draw(const app_status_t *,bool,uint64_t,uint64_t,bool);
bool dashboard_blank(void);
