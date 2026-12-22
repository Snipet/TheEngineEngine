// ui/views/engine/FrameDoc.h: the document as one stage sees it (package IE-3): every call goes to the document itself, but its
// revision is asked again only after lookAgain(). The build's (kit/bind/host/BuildDoc.h) is dear, a hash of every value it
// has, and a stage looks at its model many times a frame.
//
// The stage looks again at each step, and as a drawing or a page of words begins: so at rest it asks once a frame, and twice
// on a frame that is drawn, and what is drawn is the document as it is, whoever wrote it. What is written through this one
// is seen at once.
#pragma once

#include "kit/bind/Fields.h"

namespace tee::ui::engine
{
    class FrameDoc final : public FieldDoc
    {
    public:
        explicit FrameDoc(FieldDoc& doc) : doc_(doc) {}

        void lookAgain() const noexcept { asked_ = false; }
        std::uint64_t revision() const override
        {
            if (!asked_)
            {
                revision_ = doc_.revision();
                asked_ = true;
            }
            return revision_;
        }

        int count() const override { return doc_.count(); }
        const FieldInfo& info(int i) const override { return doc_.info(i); }
        int find(std::string_view path) const override { return doc_.find(path); }
        double get(int i) const override { return doc_.get(i); }
        bool accepts(int i, double si, std::string* why = nullptr) const override { return doc_.accepts(i, si, why); }
        Curve16 curve(int i) const override { return doc_.curve(i); }
        Map16 map(int i) const override { return doc_.map(i); }
        bool gestureOpen() const override { return doc_.gestureOpen(); }
        void set(int i, double si) override { asked_ = false; doc_.set(i, si); }
        void setCurve(int i, const Curve16& c) override { asked_ = false; doc_.setCurve(i, c); }
        void setMap(int i, const Map16& m) override { asked_ = false; doc_.setMap(i, m); }
        void beginGesture() override { doc_.beginGesture(); }
        void endGesture() override { asked_ = false; doc_.endGesture(); }
        bool abandonGesture() override { asked_ = false; return doc_.abandonGesture(); }

    private:
        FieldDoc& doc_;
        mutable std::uint64_t revision_ = 0;
        mutable bool asked_ = false;
    };
}
