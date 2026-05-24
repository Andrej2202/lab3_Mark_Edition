
template <template<typename> class Container, typename T>
Container<T>* BallisticSimulator<Container, T>::make_proj(T c0, T c1, T c2) {
    auto* c = new Container<T>();
    c->Append(c0); 
    c->Append(c1); 
    c->Append(c2);
    return c;
}

template <template<typename> class Container, typename T>
typename BallisticSimulator<Container, T>::TrajectoryEnd 
BallisticSimulator<Container, T>::SimulateTrajectory(T angle_rad) const {
    T v0x = v0_mag_ * std::cos(angle_rad);
    T v0y = v0_mag_ * std::sin(angle_rad);
    Vector2D<Container, T> v0(v0x, v0y);

    T v_term_mag = (m_ * g_) / k_;
    Vector2D<Container, T> v_term_vec(T{0}, -v_term_mag);

    Vector2D<Container, T> V = v0 - v_term_vec;
    Vector2D<Container, T> R(T{0}, T{0});
    T t = T{0};
    T k_m_dt = (k_ / m_) * dt_;

    for (size_t i = 0; i < max_steps_; i++) {
        Vector2D<Container, T> V_next = V - V * k_m_dt;
        Vector2D<Container, T> R_next = R + V * dt_;
        t += dt_;
        Vector2D<Container, T> r = R_next + v_term_vec * t;

        T y = Ly_.Evaluate(r.ToSequence());
        if (y < -1e-6) {
            T x = Lx_.Evaluate(r.ToSequence());
            return {x, y};
        }
        V = V_next; R = R_next;
    }
    return {Lx_.Evaluate(R.ToSequence()), Ly_.Evaluate(R.ToSequence()) + v_term_vec.GetY() * t};
}

template <template<typename> class Container, typename T>
BallisticSimulator<Container, T>::BallisticSimulator(T m, T k, T v0_mag, T x1, T x2, T dt,
                                                     T g, T angle_tol, size_t max_steps, size_t max_dichotomy)
: m_(m), k_(k), v0_mag_(v0_mag), x1_(x1), x2_(x2), dt_(dt), g_(g),
  angle_tol_(angle_tol), max_steps_(max_steps), max_dichotomy_(max_dichotomy),
  Lx_(make_proj(T{0}, T{1}, T{0})), Ly_(make_proj(T{0}, T{0}, T{1}))
{
    if (k_ <= T{0} || dt_ <= T{0} || v0_mag_ <= T{0})
        throw InvalidArgumentException("BallisticSimulator", "Constructor", "k, dt, v0 must be > 0");
}

template <template<typename> class Container, typename T>
const MutableListSequence<typename BallisticSimulator<Container, T>::DichotomyStep>& 
BallisticSimulator<Container, T>::GetHistory() const {
    return history_;
}

template <template<typename> class Container, typename T>
typename BallisticSimulator<Container, T>::ZeroingReport 
BallisticSimulator<Container, T>::Run() {
    history_ = MutableListSequence<DichotomyStep>();
    T low = T{0.001}, high = std::acos(-1.0) / T{4}; //тут слабое место ибо по сути наилучший угол ~30-40 градусов при наличии сопротивления
    size_t iters = 0;
    T best_angle = low;
    TrajectoryEnd best_res = SimulateTrajectory(low);
    bool success = false;
    std::string msg = "Достигнут лимит дихотомии ";

    auto res_max = SimulateTrajectory(high);
    if (res_max.final_x < x1_) {
        history_.Append({high * 180.0 / std::acos(-1.0), res_max.final_x, false});
        return {false, best_angle, best_angle * 180.0 / std::acos(-1.0),
                res_max.final_x, res_max.final_y, 0, "Интервал цели недостижим (максимальная длина < x1) "};
    }

    for (; iters < max_dichotomy_; iters++) {
        T mid = (low + high) / T{2};
        auto res = SimulateTrajectory(mid);
        T deg = mid * 180.0 / std::acos(-1.0);
        bool hit = (res.final_x >= x1_ && res.final_x <= x2_);
        history_.Append({deg, res.final_x, hit});

        if (hit) {
            success = true; 
            best_res = res; 
            best_angle = mid;
            msg = "Пробитие "; 
            break;
        }

        if (std::abs(res.final_x - (x1_ + x2_)/T{2}) < std::abs(best_res.final_x - (x1_ + x2_)/T{2})) {
            best_res = res; 
            best_angle = mid;
        }

        if (res.final_x < x1_) low = mid; 
        else high = mid;

        if (std::abs(high - low) < angle_tol_) { msg = "Достигнут лимит угла "; break; }
    }

    if (!success) {
        msg = (best_res.final_x < x1_) ? "Недолет " : "Перелет ";
    }

    return {success, best_angle, best_angle * 180.0 / std::acos(-1.0),
            best_res.final_x, best_res.final_y, iters, msg};
}


template <template<typename> class Container, typename T>
void BallisticSimulator<Container, T>::SimulateAndStore(T angle_rad) {
    trajectory_path_ = MutableListSequence<std::pair<T, T>>();
    
    T v0x = v0_mag_ * std::cos(angle_rad);
    T v0y = v0_mag_ * std::sin(angle_rad);
    Vector2D<Container, T> v0(v0x, v0y);

    T v_term_mag = (m_ * g_) / k_;
    Vector2D<Container, T> v_term_vec(T{0}, -v_term_mag);

    Vector2D<Container, T> V = v0 - v_term_vec;
    Vector2D<Container, T> R(T{0}, T{0});
    T t = T{0};
    T k_m_dt = (k_ / m_) * dt_;

    trajectory_path_.Append({T{0}, T{0}});

    for (size_t i = 0; i < max_steps_; i++) {
        T prev_x = Lx_.Evaluate((R + v_term_vec * t).ToSequence());
        T prev_y = Ly_.Evaluate((R + v_term_vec * t).ToSequence());

        Vector2D<Container, T> V_next = V - V * k_m_dt;
        Vector2D<Container, T> R_next = R + V * dt_;
        t += dt_;
        Vector2D<Container, T> r = R_next + v_term_vec * t;

        T x = Lx_.Evaluate(r.ToSequence());
        T y = Ly_.Evaluate(r.ToSequence());
        
        if (y < -1e-6) {
            T ratio = prev_y / (prev_y - y);
            T land_x = prev_x + ratio * (x - prev_x);
            trajectory_path_.Append({land_x, T{0}});
            break;
        }
        
        trajectory_path_.Append({x, y});
        V = V_next; R = R_next;
    }
}

template <template<typename> class Container, typename T>
const MutableListSequence<std::pair<T, T>>& BallisticSimulator<Container, T>::GetTrajectoryPath() const {
    return trajectory_path_;
}