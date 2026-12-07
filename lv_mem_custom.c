#include "lvgl.h"
// Включите заголовочный файл управления памятью ESP32, в Arduino обычно доступен через esp_heap_caps.h
#include "esp_heap_caps.h"

// Реализуйте функции, требуемые LVGL. Обратите внимание, что сигнатуры функций должны соответствовать требованиям LVGL v9.
void * lv_malloc_core(size_t size)
{
    // Ключевой момент: принудительное выделение из внутренней SRAM (MALLOC_CAP_INTERNAL), а не из PSRAM
    return heap_caps_malloc(size, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
}

void * lv_realloc_core(void * p, size_t new_size)
{
    // heap_caps_realloc также может указывать caps, но обычно рекомендуется явно выделить новую память и скопировать
    // Для упрощения здесь используем realloc, предполагая, что исходный указатель уже находится во внутренней SRAM
    return heap_caps_realloc(p, new_size, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
}

void lv_free_core(void * p)
{
    heap_caps_free(p);
}

// Реализация функции мониторинга памяти
void lv_mem_monitor_core(lv_mem_monitor_t * mon_p)
{
    // 1. Очистка структуры
    lv_memset(mon_p, 0, sizeof(lv_mem_monitor_t));

    // 2. Получение информации о куче из ESP-IDF
    multi_heap_info_t info;
    // Обратите внимание: здесь должны использоваться те же caps, что и в вашей функции lv_malloc_core
    // Если вы выделяете из внутренней SRAM, используйте MALLOC_CAP_INTERNAL
    heap_caps_get_info(&info, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);

    // 3. Заполнение полей lv_mem_monitor_t
    // LVGL ожидает total_size, free_size, free_biggest_size и т.д.
    mon_p->total_size = info.total_allocated_bytes + info.total_free_bytes;
    mon_p->free_size = info.total_free_bytes;
    mon_p->free_biggest_size = info.largest_free_block;
    
    // 4. Вычисление процента использования
    if (mon_p->total_size > 0) {
        mon_p->used_pct = 100 - (mon_p->free_size * 100 / mon_p->total_size);
    } else {
        mon_p->used_pct = 0;
    }

    // 5. Фрагментация (frag_pct) — это вычисляемое значение
    // Простой алгоритм: (1 - largest_free / total_free) * 100
    // Но обратите внимание: при наличии нескольких несмежных областей кучи это значение может быть неточным
    if (mon_p->free_size > 0) {
        mon_p->frag_pct = 100 - (mon_p->free_biggest_size * 100 / mon_p->free_size);
    } else {
        mon_p->frag_pct = 0;
    }

    // Необязательно: если вы хотите отслеживать used_cnt (количество выделенных блоков), можно использовать info.allocated_blocks
    // mon_p->used_cnt = info.allocated_blocks; 
}

void lv_mem_init(void)
{
    // Поскольку используется системный heap_caps ESP32, отдельный пул памяти не требуется
    // Можно оставить пустым или добавить пользовательскую инициализацию при необходимости
}