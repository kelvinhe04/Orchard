/*
 * Copyright (C) 2026 SFG545
 *
 * This file is part of Orchard.
 *
 * Orchard is free software: you can redistribute it and/or modify it under the
 * terms of the GNU Affero General Public License as published by the Free
 * Software Foundation, either version 3 of the License, or (at your option) any
 * later version.
 *
 * Orchard is distributed in the hope that it will be useful, but WITHOUT ANY
 * WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A
 * PARTICULAR PURPOSE. See the GNU Affero General Public License for more
 * details.
 *
 * You should have received a copy of the GNU Affero General Public License
 * along with Orchard. If not, see <https://www.gnu.org/licenses/>.
 */

#pragma once

#include <QtGlobal>

// Per-frame gain that glides to a new target. QAudioSink::setVolume steps the
// gain once per device period, which clicks while a volume slider moves.
class VolumeRamp {
public:
    static constexpr qint64 kRampFrames = 960; // 20 ms at 48 kHz

    void reset(float gain) {
        m_current = m_target = gain;
        m_remaining = 0;
    }
    void setTarget(float gain) {
        m_target = gain;
        m_remaining = kRampFrames;
    }
    [[nodiscard]] bool isUnity() const { return m_remaining == 0 && m_current == 1.0f; }

    // Scales interleaved frames in place; null samples only advance the ramp.
    void apply(float *samples, qint64 frames, int channels) {
        for (qint64 frame = 0; frame < frames; ++frame) {
            if (m_remaining > 0) {
                m_current += (m_target - m_current) / float(m_remaining);
                --m_remaining;
            } else if (!samples) {
                return;
            }
            if (samples) {
                float *row = samples + frame * channels;
                for (int channel = 0; channel < channels; ++channel)
                    row[channel] *= m_current;
            }
        }
    }

private:
    float m_current{1.0f};
    float m_target{1.0f};
    qint64 m_remaining{0};
};
