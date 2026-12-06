
#include "api/api.h"

#include <stdio.h>
#include <string.h>

#include "api-commands.h"
#include "logging/log.h"



void api_handle(const command_t* command) {
  if (command->truncated) {
    printf("error: command longer than 63 characters or 4 arguments\n");
    // printf("",
    // command->name);
    return;
  }
  for (uint32_t i = 0; i < api_command_count; i++) {
    if (strcmp(command->name, api_commands[i].name) == 0) {
      if (api_commands[i].callback != NULL) {
        api_commands[i].callback(command);
      }

      return;
    }
  }

  printf("error: unknown command '%s', try help\n", command->name);
}

void api_print_telemetry(const telemetry_record_t *record) {
  // api_print_telemetry(): строка tm: <время> <напряжение %.3f> <температура %.1f>
  printf("tm: %llu %.3f %.1f\n", record->time_us, record->voltage_v,
         record->temp_c);
}