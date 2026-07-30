#pragma once

namespace mc_ghs
{

struct VTable;

struct Signature
{
public:
    VTable *vtbl_type_info;
    const char *type_name;
    void *unk_ptr;
    Signature **parent_type;

    bool IsDerivedFrom(const Signature *parent) const
    {
        const Signature *current = this;
        while (current)
        {
            if (current == parent)
                return true;
            if (!current->parent_type)
                break;

            current = *current->parent_type;
        }
        return false;
    }

    bool IsDerivedFrom(const char *parent) const
    {
        const Signature *current = this;
        while (current)
        {
            if (strcmp(current->type_name, parent) == 0)
                return true;
            if (!current->parent_type)
                break;

            current = *current->parent_type;
        }
        return false;
    }
};

} // namespace mc_ghs
