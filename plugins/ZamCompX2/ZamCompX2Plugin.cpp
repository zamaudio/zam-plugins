/*
 * ZamCompX2 Stereo compressor
 * Copyright (C) 2014  Damien Zammit <damien@zamaudio.com>
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2 of
 * the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * For a full copy of the GNU General Public License see the doc/GPL.txt file.
 */

#include "ZamCompX2Plugin.hpp"

START_NAMESPACE_DISTRHO

// -----------------------------------------------------------------------

ZamCompX2Plugin::ZamCompX2Plugin()
    : Plugin(paramCount, 3, 0)
{
    // set default values
    loadProgram(0);
}

// -----------------------------------------------------------------------
// Init

void ZamCompX2Plugin::initParameter(uint32_t index, Parameter& parameter)
{
    switch (index)
    {
    case paramAttack:
        parameter.hints      = kParameterIsAutomatable;
        parameter.name       = "Attack";
        parameter.symbol     = "att";
        parameter.unit       = "ms";
        parameter.ranges.def = 10.0f;
        parameter.ranges.min = 0.1f;
        parameter.ranges.max = 100.0f;
        break;
    case paramRelease:
        parameter.hints      = kParameterIsAutomatable;
        parameter.name       = "Release";
        parameter.symbol     = "rel";
        parameter.unit       = "ms";
        parameter.ranges.def = 80.0f;
        parameter.ranges.min = 1.0f;
        parameter.ranges.max = 500.0f;
        break;
    case paramKnee:
        parameter.hints      = kParameterIsAutomatable;
        parameter.name       = "Knee";
        parameter.symbol     = "kn";
        parameter.unit       = "dB";
        parameter.ranges.def = 0.0f;
        parameter.ranges.min = 0.0f;
        parameter.ranges.max = 8.0f;
        break;
    case paramRatio:
        parameter.hints      = kParameterIsAutomatable | kParameterIsLogarithmic;
        parameter.name       = "Ratio";
        parameter.symbol     = "rat";
        parameter.unit       = " ";
        parameter.ranges.def = 4.0f;
        parameter.ranges.min = 1.0f;
        parameter.ranges.max = 20.0f;
        break;
    case paramThresh:
        parameter.hints      = kParameterIsAutomatable;
        parameter.name       = "Threshold";
        parameter.symbol     = "thr";
        parameter.unit       = "dB";
        parameter.ranges.def = 0.0f;
        parameter.ranges.min = -80.0f;
        parameter.ranges.max = 0.0f;
        break;
    case paramMakeup:
        parameter.hints      = kParameterIsAutomatable;
        parameter.name       = "Makeup";
        parameter.symbol     = "mak";
        parameter.unit       = "dB";
        parameter.ranges.def = 0.0f;
        parameter.ranges.min = 0.0f;
        parameter.ranges.max = 30.0f;
        break;
    case paramSlew:
        parameter.hints      = kParameterIsAutomatable;
        parameter.name       = "Slew";
        parameter.symbol     = "slew";
        parameter.unit       = " ";
        parameter.ranges.def = 1.0f;
        parameter.ranges.min = 1.0f;
        parameter.ranges.max = 150.0f;
        break;
    case paramSidechain:
        parameter.hints      = kParameterIsAutomatable | kParameterIsBoolean;
        parameter.name       = "Sidechain";
        parameter.symbol     = "sidechain";
        parameter.unit       = " ";
        parameter.ranges.def = 0.0f;
        parameter.ranges.min = 0.0f;
        parameter.ranges.max = 1.0f;
        break;
    case paramStereo:
        parameter.hints      = kParameterIsAutomatable | kParameterIsBoolean;
        parameter.name       = "Stereo Detection";
        parameter.symbol     = "stereodet";
        parameter.unit       = " ";
        parameter.ranges.def = 0.0f;
        parameter.ranges.min = 0.0f;
        parameter.ranges.max = 1.0f;
        break;
    case paramGainRed:
        parameter.hints      = kParameterIsOutput;
        parameter.name       = "Gain Reduction";
        parameter.symbol     = "gr";
        parameter.unit       = "dB";
        parameter.ranges.def = 0.0f;
        parameter.ranges.min = 0.0f;
        parameter.ranges.max = 20.0f;
        break;
    case paramOutputLevel:
        parameter.hints      = kParameterIsOutput;
        parameter.name       = "Output Level";
        parameter.symbol     = "outlevel";
        parameter.unit       = "dB";
        parameter.ranges.def = -45.0f;
        parameter.ranges.min = -45.0f;
        parameter.ranges.max = 20.0f;
        break;
    }
}

void ZamCompX2Plugin::initAudioPort(bool input, uint32_t index, AudioPort& port)
{
	Plugin::initAudioPort(input, index, port);

	if ((index == 2) && input) {
		port.hints |= kAudioPortIsSidechain;
		port.name = "Sidechain Input";
		port.symbol = "sidechain_in";
	}
}

void ZamCompX2Plugin::initProgramName(uint32_t index, String& programName)
{
	switch(index) {
	case 0:
		programName = "Zero";
		break;
	case 1:
		programName = "PoppySnare";
		break;
	case 2:
		programName = "VocalLeveller";
		break;
	}
}

void ZamCompX2Plugin::loadProgram(uint32_t index)
{
	switch(index) {
	case 0:
		attack = 10.0;
		release = 80.0;
		knee = 0.0;
		ratio = 4.0;
		thresdb = 0.0;
		makeup = 0.0;
		gainred = 0.0;
		slewfactor = 1.0;
		sidechain = 0.0;
		stereodet = 0.0;
		outlevel = -45.0;
		break;
	case 1:
		attack = 10.0;
		release = 10.0;
		knee = 1.0;
		ratio = 5.0;
		thresdb = -18.0;
		makeup = 6.0;
		gainred = 0.0;
		slewfactor = 20.0;
		sidechain = 0.0;
		stereodet = 1.0;
		outlevel = -45.0;
		break;
	case 2:
		attack = 50.0;
		release = 400.0;
		knee = 8.0;
		ratio = 5.0;
		thresdb = -16.0;
		makeup = 9.0;
		gainred = 0.0;
		slewfactor = 1.0;
		sidechain = 0.0;
		stereodet = 1.0;
		outlevel = -45.0;
		break;
	}

	activate();
}

// -----------------------------------------------------------------------
// Internal data

float ZamCompX2Plugin::getParameterValue(uint32_t index) const
{
    switch (index)
    {
    case paramAttack:
        return attack;
        break;
    case paramRelease:
        return release;
        break;
    case paramKnee:
        return knee;
        break;
    case paramRatio:
        return ratio;
        break;
    case paramThresh:
        return thresdb;
        break;
    case paramMakeup:
        return makeup;
        break;
    case paramSlew:
        return slewfactor;
        break;
    case paramSidechain:
        return sidechain;
        break;
    case paramStereo:
        return stereodet;
        break;
    case paramGainRed:
        return gainred;
        break;
    case paramOutputLevel:
        return outlevel;
        break;
    default:
        return 0.0f;
    }
}

void ZamCompX2Plugin::setParameterValue(uint32_t index, float value)
{
    switch (index)
    {
    case paramAttack:
        attack = value;
        break;
    case paramRelease:
        release = value;
        break;
    case paramKnee:
        knee = value;
        break;
    case paramRatio:
        ratio = value;
        break;
    case paramThresh:
        thresdb = value;
        break;
    case paramMakeup:
        makeup = value;
        break;
    case paramSlew:
        slewfactor = value;
        break;
    case paramSidechain:
        sidechain = value;
        break;
    case paramStereo:
        stereodet = value;
        break;
    case paramGainRed:
        gainred = value;
        break;
    case paramOutputLevel:
        outlevel = value;
        break;
    }
}

// -----------------------------------------------------------------------
// Process

void ZamCompX2Plugin::activate()
{
    gainred = 0.0f;
    outlevel = -45.0f;
    oldL_yl = oldL_y1 = oldR_yl = oldR_y1 = oldL_yg = oldR_yg = 0.f;
    Lgain = 1.0f;
    Rgain = 1.0f;
    pump_counterL  = 0;
    pump_counterR  = 0;
    pump_cooldownL = 0;
    pump_cooldownR = 0;
    pump_armedL    = true;
    pump_armedR    = true;
    hyst           = 3.f;
}

void ZamCompX2Plugin::run(const float** inputs, float** outputs, uint32_t frames)
{
	float srate = getSampleRate();
	float width = (6.f * knee) + 0.01;
        float cdb=0.f;
        float release_coeff = exp(-1000.f/(release * srate));
        float attack_coeff = exp(-1000.f/(attack * srate));
        float delay_samples = (slewfactor - 1.f) * 4.f * srate / 48000.;
        float gain_smooth = exp(-1000.f / (2.f * srate));
        uint32_t pump_cooldown_samples = (uint32_t)(logf(0.1f) / logf(release_coeff)
                                                + logf(0.1f) / logf(attack_coeff));
	int stereo = (stereodet < 0.5) ? STEREOLINK_AVERAGE : STEREOLINK_MAX;
	bool usesidechain = (sidechain < 0.5) ? false : true;

	float max = 0.f;
	float lgaininp = 0.f;
	float rgaininp = 0.f;
        float Lxg, Lxl, Lyg, Lyl;
        float Rxg, Rxl, Ryg, Ryl;
        float checkwidth = 0.f;
	uint32_t i;
	float in0;
	float in1;
	float ingain;

        for (i = 0; i < frames; i++) {
                in0 = inputs[0][i];
		in1 = inputs[1][i];
		ingain = usesidechain ? inputs[2][i] : fmaxf(in0, in1);
		Lyg = Ryg = 0.f;
                if (usesidechain) {
			Lxg = (ingain==0.f) ? -160.f : to_dB(fabsf(ingain));
                	Rxg = Lxg;
		} else {
			Lxg = (in0==0.f) ? -160.f : to_dB(fabsf(in0));
			Rxg = (in1==0.f) ? -160.f : to_dB(fabsf(in1));
		}
                Lxg = sanitize_denormal(Lxg);
                Rxg = sanitize_denormal(Rxg);

		checkwidth = 2.f*fabsf(Lxg-thresdb);
                if (2.f*(Lxg-thresdb) < -width) {
                        Lyg = Lxg;
                } else if (checkwidth <= width) {
			Lyg = Lxg + (1.f/ratio-1.f)*(Lxg-thresdb+width/2.f)*(Lxg-thresdb+width/2.f)/(2.f*width);
			Lyg = sanitize_denormal(Lyg);
                } else if (2.f*(Lxg-thresdb) > width) {
                        Lyg = thresdb + (Lxg-thresdb)/ratio;
                        Lyg = sanitize_denormal(Lyg);
                }

		checkwidth = 2.f*fabsf(Rxg-thresdb);
                if (2.f*(Rxg-thresdb) < -width) {
                        Ryg = Rxg;
                } else if (checkwidth <= width) {
			Ryg = Rxg + (1.f/ratio-1.f)*(Rxg-thresdb+width/2.f)*(Rxg-thresdb+width/2.f)/(2.f*width);
			Ryg = sanitize_denormal(Ryg);
                } else if (2.f*(Rxg-thresdb) > width) {
                        Ryg = thresdb + (Rxg-thresdb)/ratio;
                        Ryg = sanitize_denormal(Ryg);
                }

                if (stereo == STEREOLINK_UNCOUPLED) {
                        Lxl = Lxg - Lyg;
                        Rxl = Rxg - Ryg;
                } else if (stereo == STEREOLINK_MAX) {
                        float Ldiff = Lxg - Lyg;
                        float Rdiff = Rxg - Ryg;
                        Lxl = Rxl = (fabsf(Ldiff) > fabsf(Rdiff)) ? Ldiff : Rdiff;
                } else {
                        Lxl = Rxl = (Lxg - Lyg + Rxg - Ryg) / 2.f;
                }

                oldL_yl = sanitize_denormal(oldL_yl);
		if (Lxl < oldL_yl) {
			Lyl = release_coeff * oldL_yl + (1.f-release_coeff)*Lxl;
		} else if (Lxl > oldL_yl) {
			Lyl = attack_coeff * oldL_yl + (1.f-attack_coeff)*Lxl;
		} else {
			Lyl = Lxl;
		}
                Lyl = sanitize_denormal(Lyl);

		// pump trigger detection using envelope follower
		if (pump_cooldownL > 0) pump_cooldownL--;

		if (pump_armedL && pump_cooldownL == 0) {
			if ((delay_samples > 0.f) && (Lyl > hyst)) {
				pump_armedL    = false;
				pump_counterL  = (uint32_t)delay_samples;
				pump_cooldownL = pump_cooldown_samples;
			}
		}
		if (pump_counterL == 0 && pump_cooldownL == 0) {
			if (Lyl < hyst && !pump_armedL) {
				pump_armedL = true;
			}
		} else if (pump_counterL > 0) {
			pump_counterL--;
		}

                cdb = (pump_counterL > 0) ? 0.f : Lyl;
                float target_gainL = from_dB(-cdb);
                Lgain = gain_smooth * Lgain + (1.f - gain_smooth) * target_gainL;

                gainred = cdb;

                oldR_y1 = sanitize_denormal(oldR_y1);
		if (Rxl < oldR_yl) {
			Ryl = release_coeff * oldR_yl + (1.f-release_coeff)*Rxl;
		} else if (Rxl > oldR_yl) {
			Ryl = attack_coeff * oldR_yl + (1.f-attack_coeff)*Rxl;
		} else {
			Ryl = Rxl;
		}
                Ryl = sanitize_denormal(Ryl);

		// pump trigger detection using envelope follower
		if (pump_cooldownR > 0) pump_cooldownR--;

		if (pump_armedR && pump_cooldownR == 0) {
			if ((delay_samples > 0.f) && (Ryl > hyst)) {
				pump_armedR    = false;
				pump_counterR  = (uint32_t)delay_samples;
				pump_cooldownR = pump_cooldown_samples;
			}
		}
		if (pump_counterR == 0 && pump_cooldownR == 0) {
			if (Ryl < hyst && !pump_armedR) {
				pump_armedR = true;
			}
		} else if (pump_counterR > 0) {
			pump_counterR--;
		}

                cdb = (pump_counterR > 0) ? 0.f : Ryl;
                float target_gainR = from_dB(-cdb);
                Rgain = gain_smooth * Rgain + (1.f - gain_smooth) * target_gainR;

		gainred = (fabsf(gainred) > fabsf(cdb)) ? gainred : cdb;

		lgaininp = in0 * Lgain;
		rgaininp = in1 * Rgain;
                outputs[0][i] = lgaininp * from_dB(makeup);
                outputs[1][i] = rgaininp * from_dB(makeup);

		max = (fabsf(fmaxf(outputs[0][i], outputs[1][i])) > max) ? fabsf(fmaxf(outputs[0][i], outputs[1][i])) : sanitize_denormal(max);

                oldL_yl = Lyl;
                oldR_yl = Ryl;
                oldL_yg = Lyg;
                oldR_yg = Ryg;
        }
	outlevel = (max == 0.f) ? -45.f : to_dB(max); // relative to - thresdb;
    }

// -----------------------------------------------------------------------

Plugin* createPlugin()
{
    return new ZamCompX2Plugin();
}

// -----------------------------------------------------------------------

END_NAMESPACE_DISTRHO
