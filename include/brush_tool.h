#pragma once
#include "tool.h"

// Factory function to create a new brush tool
Tool *brush_tool_create(void);
void brush_tool_destroy(Tool *tool);