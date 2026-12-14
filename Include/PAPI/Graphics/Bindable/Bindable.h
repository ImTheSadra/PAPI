#pragma once

namespace Pengine::PAPI{
    class IBindable {
    public:
        IBindable();
        ~IBindable();

        virtual void Bind() = 0;
    private:

    };
};