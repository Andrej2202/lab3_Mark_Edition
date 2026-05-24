#pragma once
#include "Vector.hpp"
#include "LinearForm.hpp"
#include <MutableListSequence.hpp>
#include <cmath>
#include <Exceptions.hpp>
#include <string>
#include <utility>
#include <algorithm>

template <template<typename> class Container, typename T>
class BallisticSimulator {
public:
    struct DichotomyStep {
        T angle_deg;
        T range;
        bool hit;
    };
    struct ZeroingReport {
        bool success;
        T optimal_angle_rad, optimal_angle_deg, final_x, final_y;
        size_t dichotomy_iters;
        std::string status_msg;
    };

private:
    T m_, k_, v0_mag_, x1_, x2_, dt_, g_;
    T angle_tol_;
    size_t max_steps_, max_dichotomy_;
    LinearForm<Container, T> Lx_, Ly_;

    MutableListSequence<DichotomyStep> history_;
    MutableListSequence<std::pair<T, T>> trajectory_path_;

    struct TrajectoryEnd { T final_x, final_y; };

    static Container<T>* make_proj(T c0, T c1, T c2);
    TrajectoryEnd SimulateTrajectory(T angle_rad) const;

public:
    BallisticSimulator(T m, T k, T v0_mag, T x1, T x2, T dt,
                       T g = 9.81, T angle_tol = 1e-4, size_t max_steps = 50000, size_t max_dichotomy = 60);
    
    const MutableListSequence<DichotomyStep>& GetHistory() const;
    
    
    void SimulateAndStore(T angle_rad);
    const MutableListSequence<std::pair<T, T>>& GetTrajectoryPath() const;

    ZeroingReport Run();
};

#include "BallisticSimulator.tpp"