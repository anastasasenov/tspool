#include "tspool.hpp"
#include <iostream>
#include <array>
#include <queue>
#include <cassert>
#include <exception>
#include <cstdlib>
#include <atomic>
#include <future>
#include <condition_variable>
#include <time.h>
#include <unistd.h>
#include <math.h>
#include <semaphore.h>


void Log(const char* pszTxt) {

    std::cout << "[ " << time(nullptr) << " ] : "
        << pszTxt << std::endl << std::flush;
}

void UTSanity() {

    Log( __PRETTY_FUNCTION__ );
   
    struct TTest : public tsp::TSPool::IRunnable {

        std::atomic<bool> m_bDone { };

        void Run() final {
            if ( ! m_bDone) {
                Log( "run once" );
                m_bDone = true;
            }
        }

        bool HasPause() final {
            return false;
        }
    };

    auto sp = std::make_shared<TTest>();
    assert( sp );
    assert( ! sp->m_bDone );

    tsp::TSPool tp( { sp }, 1 );

    while( ! sp->m_bDone ) {
        usleep( 0 );
    }

    assert( sp->m_bDone );
}

void UTThreadId() {

    Log( __PRETTY_FUNCTION__ );

    struct TAId : public tsp::TSPool::IRunnable {

        std::atomic<bool> m_bInit { };
        std::atomic<std::thread::id> m_tid { };

        void Run() final {

            if ( ! m_bInit ) {

                m_bInit = true;
                m_tid = std::this_thread::get_id();
                return;

            } else if ( std::this_thread::get_id() != m_tid ) {

                return;
            }
            
            assert( std::this_thread::get_id() == m_tid );
        }

        bool HasPause() final {
            return false;
        }
    };

    tsp::TSPool::VRunnable vR;
    for (int i = 0; i < 100; i ++) {

        auto sp = std::make_shared<TAId>();
        assert( sp );
        vR.emplace_back( sp );
    }

    tsp::TSPool tp( vR, 3 );

    bool bDone { };
    while ( ! bDone ) {
        usleep( 0 );
        for (const auto& e : vR) {
            auto* pT = static_cast<TAId*>(e.get());
            bDone = pT->m_bInit;
            if ( ! bDone ) break;
        }
    }

    Log( "done" );
}

int main() {

    srand(time(nullptr));

    UTSanity();
    UTThreadId();

    Log( "OK" );

    return 0;
}


