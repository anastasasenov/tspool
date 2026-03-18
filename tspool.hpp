#pragma once

#include <mutex>
#include <thread>
#pragma once
/*
 * MIT License
 * 
 * Copyright (c) 2025 AA
 * 
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 * 
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 * 
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#include <vector>
#include <memory>
#include <atomic>
#include <cassert>


namespace tsp {

/**
 * @brief ThreadStaticPool class
 * Manage collection of threads. */
struct TSPool {

    /** runnable interface */
    struct IRunnable {
        /** Destructor */
        virtual ~IRunnable() { }
        /**
        * @brief Run() - runnable entry point
        * @param pTP - thread pool ptr */
        virtual void Run(void) = 0;
        /**
        * @brief HasPause() - pause runnable
        * @return true - pause, false - running  */
        virtual bool HasPause(void) = 0;
    };

    using VThread = std::vector<std::shared_ptr<std::thread>>;
    using VRunnable = std::vector<std::shared_ptr<IRunnable>>;

    /** Constructor */
    TSPool(const VRunnable& vRunnable, unsigned uPoolSize = 2)
        : m_vRunnable( vRunnable )
        , m_uPoolSize( uPoolSize ) {

        assert( m_uPoolSize );
        assert( ! m_vRunnable.empty() );

        m_vspThread.resize( m_uPoolSize );
        for ( unsigned i = 0; i < m_uPoolSize; i ++ ) {

            m_vspThread[ i ] =  std::make_shared<std::thread>(threadEntry, this);
            assert( m_vspThread[ i ] );
        }
    }

    /** Destructor */
    virtual ~TSPool() {

        m_bDownloading = true;
        for (auto e : m_vspThread) {

            assert( e );
            e->join();
        }
    }

    /** Deleted copy constructors */
    TSPool(const TSPool&) = delete;
    TSPool(TSPool&&) = delete;

    /** Deleted assignment operators */
    TSPool& operator=(const TSPool&) = delete;
    TSPool& operator=(TSPool&&) = delete;

protected:

    /**
     * @brief threadEntry() - thread entry point
     * @param pTP - thread pool ptr */
    static void threadEntry(TSPool* pTP);

    /**
     * @brief Entry() - thread entry */
    void Entry() const {

        while ( ! m_bDownloading ) {

            for (auto& e : m_vRunnable) {

                assert( e );

                if ( e->HasPause() ) continue;

                try {

                    e->Run();

                } catch (...) {

                    /** @NOP */

                }
            }
        }
    }

protected:

    const unsigned m_uPoolSize; // poolSize - number of threads
    const VRunnable m_vRunnable; // runnable container

    VThread m_vspThread; // container of threads
    std::atomic<bool> m_bDownloading { }; // downloading tpool
};

inline void TSPool::threadEntry(TSPool* pTP) {

    assert( pTP );
    pTP->Entry();
}

} // namespace tsp
