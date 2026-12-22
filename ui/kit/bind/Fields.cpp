// ui/kit/bind/Fields.cpp: see Fields.h.
#include "kit/bind/Fields.h"

#include <algorithm>
#include <cmath>

namespace tee::ui
{
    int FieldDoc::find(std::string_view path) const
    {
        for (int i = 0; i < count(); ++i)
            if (info(i).path == path)
                return i;
        return -1;
    }

    std::vector<int> arrayElements(const FieldDoc& doc, std::string_view arrayPath)
    {
        std::vector<int> out;
        for (int i = 0; i < doc.count(); ++i)
            if (!arrayPath.empty() && doc.info(i).array == arrayPath)
                out.push_back(i);
        std::sort(out.begin(), out.end(), [&](int a, int b) { return doc.info(a).element < doc.info(b).element; });
        return out;
    }

    std::vector<std::string> sectionsOf(const FieldDoc& doc)
    {
        std::vector<std::string> out;
        for (int i = 0; i < doc.count(); ++i)
        {
            const std::string s(doc.info(i).section());
            if (std::find(out.begin(), out.end(), s) == out.end())
                out.push_back(s);
        }
        return out;
    }

    double clampTo(const FieldInfo& f, double v) noexcept
    {
        if (!std::isfinite(v))
            return f.def;
        switch (f.kind)
        {
            case FieldKind::toggle: return v >= 0.5 ? 1.0 : 0.0;
            case FieldKind::integer:
            case FieldKind::choice: return std::clamp(std::round(v), f.min, std::max(f.min, f.max));
            case FieldKind::number:
            case FieldKind::curve:
            case FieldKind::map: break;
        }
        return std::clamp(v, f.min, std::max(f.min, f.max));
    }

    MemoryDoc::MemoryDoc(std::vector<FieldInfo> fields) : fields_(std::move(fields))
    {
        const std::size_t n = fields_.size();
        now_.values.resize(n);
        now_.curves.resize(n);
        now_.maps.resize(n);
        reset();
        undo_.clear();
        forgetEnded();
    }

    void MemoryDoc::reset()
    {
        beginGesture();
        for (std::size_t i = 0; i < fields_.size(); ++i)
        {
            const FieldInfo& f = fields_[i];
            now_.values[i] = clampTo(f, f.def);
            if (f.kind == FieldKind::curve)          // a plain ramp across x, at the range's middle
            {
                Curve16 c;
                c.n = 8;
                for (int k = 0; k < c.n; ++k)
                {
                    const double t = static_cast<double>(k) / (c.n - 1);
                    c.x[static_cast<std::size_t>(k)] = f.axisLo[0] + (f.axisHi[0] - f.axisLo[0]) * t;
                    c.y[static_cast<std::size_t>(k)] = f.min + (f.max - f.min) * (0.25 + 0.5 * t);
                }
                now_.curves[i] = c;
            }
            if (f.kind == FieldKind::map)
            {
                Map16 m;
                m.nx = m.ny = 8;
                for (int k = 0; k < 8; ++k)
                {
                    const double t = static_cast<double>(k) / 7.0;
                    m.x[static_cast<std::size_t>(k)] = f.axisLo[0] + (f.axisHi[0] - f.axisLo[0]) * t;
                    m.y[static_cast<std::size_t>(k)] = f.axisLo[1] + (f.axisHi[1] - f.axisLo[1]) * t;
                }
                for (int j = 0; j < 8; ++j)
                    for (int k = 0; k < 8; ++k)
                        m.z[static_cast<std::size_t>(j)][static_cast<std::size_t>(k)] = f.def;
                now_.maps[i] = m;
            }
        }
        changed();
        endGesture();
    }

    void MemoryDoc::changed() { ++revision_; }

    void MemoryDoc::forgetEnded()
    {
        justEnded_ = false;
        heldRedo_.clear();
    }

    template <typename Write>
    void MemoryDoc::write(Write&& w)
    {
        const bool alone = depth_ == 0;
        beginGesture();
        w();
        changed();
        endGesture();
        if (alone)
            forgetEnded();
    }

    void MemoryDoc::set(int i, double si)
    {
        const double v = clampTo(fields_[static_cast<std::size_t>(i)], si);
        if (v == now_.values[static_cast<std::size_t>(i)])
            return;
        write([&] { now_.values[static_cast<std::size_t>(i)] = v; });
    }

    void MemoryDoc::setCurve(int i, const Curve16& c)
    {
        const FieldInfo& f = fields_[static_cast<std::size_t>(i)];
        Curve16 k = c;
        k.n = std::clamp(k.n, 0, kTableMax);
        for (std::size_t p = 0; p < kTableMax; ++p)
            k.y[p] = std::clamp(k.y[p], f.min, f.max);
        if (k == now_.curves[static_cast<std::size_t>(i)])
            return;
        write([&] { now_.curves[static_cast<std::size_t>(i)] = k; });
    }

    void MemoryDoc::setMap(int i, const Map16& m)
    {
        const FieldInfo& f = fields_[static_cast<std::size_t>(i)];
        Map16 k = m;
        k.nx = std::clamp(k.nx, 0, kTableMax);
        k.ny = std::clamp(k.ny, 0, kTableMax);
        for (auto& row : k.z)
            for (double& z : row)
                z = std::clamp(z, f.min, f.max);
        if (k == now_.maps[static_cast<std::size_t>(i)])
            return;
        write([&] { now_.maps[static_cast<std::size_t>(i)] = k; });
    }

    void MemoryDoc::beginGesture()
    {
        if (depth_++ == 0)
        {
            forgetEnded();   // (a new gesture: the one before is no longer "just ended")
            before_ = now_;
        }
    }

    void MemoryDoc::endGesture()
    {
        if (depth_ <= 0)
            return;
        if (--depth_ == 0 && !(before_ == now_))
        {
            undo_.push_back(std::move(before_));
            heldRedo_ = std::move(redo_);   // (held: abandonGesture may still take this step back)
            redo_.clear();
            justEnded_ = true;
        }
    }

    bool MemoryDoc::abandonGesture()
    {
        if (depth_ > 0)
        {
            // The redo stack is dropped only at a gesture's end, so it is still as it was.
            if (!(now_ == before_))
            {
                now_ = before_;
                changed();
            }
            return true;
        }
        if (!justEnded_)
            return false;
        now_ = std::move(undo_.back());
        undo_.pop_back();
        redo_ = std::move(heldRedo_);
        forgetEnded();
        changed();
        return true;
    }

    void MemoryDoc::undo()
    {
        if (undo_.empty() || depth_ != 0)
            return;
        forgetEnded();
        redo_.push_back(std::move(now_));
        now_ = std::move(undo_.back());
        undo_.pop_back();
        changed();
    }

    void MemoryDoc::redo()
    {
        if (redo_.empty() || depth_ != 0)
            return;
        forgetEnded();
        undo_.push_back(std::move(now_));
        now_ = std::move(redo_.back());
        redo_.pop_back();
        changed();
    }
}
