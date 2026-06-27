#pragma once

class interface
{
   interface(const interface&) = delete;
   interface& operator=(const interface&) = delete;
public:
   virtual ~interface() = default;
   interface() = default;
};