#include "bof.h"
#include "bof_ntapi.h"

void go(char* args, int len) {
    (void)args;
    (void)len;
    // Step 1: Get PEB
    #ifdef _WIN64
        PEB* peb = (PEB*)__readgsqword(0x60);
    #else
        PEB* peb = (PEB*)__readfsdword(0x30);
    #endif

    // Step 2: Get the list head
    LIST_ENTRY* listHead = &peb->Ldr->InMemoryOrderModuleList;  // circular list anchor / stop marker
    LIST_ENTRY* current = peb->Ldr->InMemoryOrderModuleList.Flink; // first module in list

    // Step 3: Walk until we're back at the head (circular list)
    while (current != listHead) {

        // Step 4: get the full entry from the LIST_ENTRY pointer
        LDR_DATA_TABLE_ENTRY* entry = CONTAINING_RECORD(
            current,
            LDR_DATA_TABLE_ENTRY,
            InMemoryOrderLinks
        );

        // Step 5: Print name and base address
        if (entry->BaseDllName.Buffer != NULL) {
            _printf("%-40ls base %p\n",
                entry->BaseDllName.Buffer,
                entry->DllBase);
        }

        current = current->Flink; // walk forward through list of structs
    }

}