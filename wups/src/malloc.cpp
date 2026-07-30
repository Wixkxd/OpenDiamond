#include <cstddef>
#include <malloc.h>
#include <mutex>

#include <coreinit/memorymap.h>
#include <coreinit/title.h>
#include <sys/reent.h>

#include <libs/mc/internal/mc_allocator.h>

extern "C" void *__real_malloc(size_t size);
extern "C" void *__real_calloc(size_t count, size_t size);
extern "C" void *__real_realloc(void *ptr, size_t size);
extern "C" void *__real_memalign(size_t alignment, size_t size);
extern "C" void __real_free(void *ptr);
extern "C" struct mallinfo __real_mallinfo(void);
extern "C" void __real_malloc_stats(void);
extern "C" int __real_mallopt(int param, int value);
extern "C" size_t __real_malloc_usable_size(void *ptr);
extern "C" void *__real_valloc(size_t size);
extern "C" void *__real_pvalloc(size_t size);
extern "C" int __real_malloc_trim(size_t pad);
extern "C" void *__real__malloc_r(struct _reent *reent, size_t size);
extern "C" void *__real__calloc_r(struct _reent *reent, size_t count, size_t size);
extern "C" void *__real__realloc_r(struct _reent *reent, void *ptr, size_t size);
extern "C" void *__real__memalign_r(struct _reent *reent, size_t alignment, size_t size);
extern "C" void __real__free_r(struct _reent *reent, void *ptr);
extern "C" struct mallinfo __real__mallinfo_r(struct _reent *reent);
extern "C" void __real__malloc_stats_r(struct _reent *reent);
extern "C" int __real__mallopt_r(struct _reent *reent, int param, int value);
extern "C" size_t __real__malloc_usable_size_r(struct _reent *reent, void *ptr);
extern "C" void *__real__valloc_r(struct _reent *reent, size_t size);
extern "C" void *__real__pvalloc_r(struct _reent *reent, size_t size);
extern "C" int __real__malloc_trim_r(struct _reent *reent, size_t pad);

bool gUseMinecraftAllocator = false;
bool gAllocatorTitleChecked = false;
bool gMinecraftAllocatorEnabled = false;

namespace
{
    constexpr uint64_t MINECRAFT_WIIU_JP_TITLE_ID = 0x00050000101D7500ULL;
    constexpr uint64_t MINECRAFT_WIIU_US_TITLE_ID = 0x00050000101D9D00ULL;
    constexpr uint64_t MINECRAFT_WIIU_EU_TITLE_ID = 0x00050000101DBE00ULL;

    bool UseMinecraftAllocator()
    {
        if (!gMinecraftAllocatorEnabled)
            return false;

        if (gAllocatorTitleChecked)
            return gUseMinecraftAllocator;

        uint64_t titleId = OSGetTitleID();
        gUseMinecraftAllocator =
                titleId == MINECRAFT_WIIU_JP_TITLE_ID ||
                titleId == MINECRAFT_WIIU_US_TITLE_ID ||
                titleId == MINECRAFT_WIIU_EU_TITLE_ID;
        gAllocatorTitleChecked = true;

        return gUseMinecraftAllocator;
    }

    inline bool UseRealAllocator()
    {
        return !UseMinecraftAllocator();
    }

    inline size_t AlignUp(size_t value, size_t alignment)
    {
        return (value + alignment - 1) & ~(alignment - 1);
    }
}

extern "C" void *__wrap_malloc(size_t size)
{
    if (UseRealAllocator())
        return __real_malloc(size);
    return mc_allocator::malloc(size);
}

extern "C" void *__wrap_calloc(size_t count, size_t size)
{
    if (UseRealAllocator())
        return __real_calloc(count, size);
    return mc_allocator::calloc(count, size);
}

extern "C" void *__wrap_realloc(void *ptr, size_t size)
{
    if (UseRealAllocator())
        return __real_realloc(ptr, size);
    return mc_allocator::realloc(ptr, size);
}

extern "C" void *__wrap_memalign(size_t alignment, size_t size)
{
    if (UseRealAllocator())
        return __real_memalign(alignment, size);
    return mc_allocator::memalign(alignment, size);
}

extern "C" void __wrap_free(void *ptr)
{
    if (UseRealAllocator())
    {
        __real_free(ptr);
        return;
    }
    return mc_allocator::free(ptr);
}

extern "C" struct mallinfo __wrap_mallinfo(void)
{
    if (UseRealAllocator())
        return __real_mallinfo();
    return {};
}

extern "C" void __wrap_malloc_stats(void)
{
    if (UseRealAllocator())
        __real_malloc_stats();
}

extern "C" int __wrap_mallopt(int param, int value)
{
    if (UseRealAllocator())
        return __real_mallopt(param, value);
    return 0;
}

extern "C" size_t __wrap_malloc_usable_size(void *ptr)
{
    if (UseRealAllocator())
        return __real_malloc_usable_size(ptr);
    return 0;
}

extern "C" void *__wrap_valloc(size_t size)
{
    if (UseRealAllocator())
        return __real_valloc(size);
    return mc_allocator::memalign(OS_PAGE_SIZE, size);
}

extern "C" void *__wrap_pvalloc(size_t size)
{
    if (UseRealAllocator())
        return __real_pvalloc(size);
    return mc_allocator::memalign(OS_PAGE_SIZE, AlignUp(size, OS_PAGE_SIZE));
}

extern "C" int __wrap_malloc_trim(size_t pad)
{
    if (UseRealAllocator())
        return __real_malloc_trim(pad);
    return 0;
}

extern "C" void *__wrap__malloc_r(struct _reent *reent, size_t size)
{
    if (UseRealAllocator())
        return __real__malloc_r(reent, size);
    return mc_allocator::malloc(size);
}

extern "C" void *__wrap__calloc_r(struct _reent *reent, size_t count, size_t size)
{
    if (UseRealAllocator())
        return __real__calloc_r(reent, count, size);
    return mc_allocator::calloc(count, size);
}

extern "C" void *__wrap__realloc_r(struct _reent *reent, void *ptr, size_t size)
{
    if (UseRealAllocator())
        return __real__realloc_r(reent, ptr, size);
    return mc_allocator::realloc(ptr, size);
}

extern "C" void *__wrap__memalign_r(struct _reent *reent, size_t alignment, size_t size)
{
    if (UseRealAllocator())
        return __real__memalign_r(reent, alignment, size);
    return mc_allocator::memalign(alignment, size);
}

extern "C" void __wrap__free_r(struct _reent *reent, void *ptr)
{
    if (UseRealAllocator())
    {
        __real__free_r(reent, ptr);
        return;
    }
    return mc_allocator::free(ptr);
}

extern "C" struct mallinfo __wrap__mallinfo_r(struct _reent *reent)
{
    if (UseRealAllocator())
        return __real__mallinfo_r(reent);
    return {};
}

extern "C" void __wrap__malloc_stats_r(struct _reent *reent)
{
    if (UseRealAllocator())
        __real__malloc_stats_r(reent);
}

extern "C" int __wrap__mallopt_r(struct _reent *reent, int param, int value)
{
    if (UseRealAllocator())
        return __real__mallopt_r(reent, param, value);
    return 0;
}

extern "C" size_t __wrap__malloc_usable_size_r(struct _reent *reent, void *ptr)
{
    if (UseRealAllocator())
        return __real__malloc_usable_size_r(reent, ptr);
    return 0;
}

extern "C" void *__wrap__valloc_r(struct _reent *reent, size_t size)
{
    if (UseRealAllocator())
        return __real__valloc_r(reent, size);
    return mc_allocator::memalign(OS_PAGE_SIZE, size);
}

extern "C" void *__wrap__pvalloc_r(struct _reent *reent, size_t size)
{
    if (UseRealAllocator())
        return __real__pvalloc_r(reent, size);
    return mc_allocator::memalign(OS_PAGE_SIZE, AlignUp(size, OS_PAGE_SIZE));
}

extern "C" int __wrap__malloc_trim_r(struct _reent *reent, size_t pad)
{
    if (UseRealAllocator())
        return __real__malloc_trim_r(reent, pad);
    return 0;
}
