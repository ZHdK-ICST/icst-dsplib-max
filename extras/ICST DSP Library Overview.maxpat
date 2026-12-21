{
	"patcher": {
		"fileversion": 1,
		"appversion": {
			"major": 9,
			"minor": 0,
			"revision": 0,
			"architecture": "arm64",
			"modernui": 1
		},
		"classnamespace": "box",
		"rect": [ 100.0, 80.0, 860.0, 540.0 ],
		"bglocked": 0,
		"openinpresentation": 0,
		"default_fontsize": 12.0,
		"default_fontface": 0,
		"default_fontname": "Arial",
		"gridonopen": 1,
		"gridsize": [ 15.0, 15.0 ],
		"gridsnaponopen": 1,
		"objectsnaponopen": 1,
		"statusbarvisible": 2,
		"toolbarvisible": 1,
		"boxes": [
			{
				"box": {
					"fontface": 1,
					"fontsize": 24.0,
					"id": "obj-1",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 28.0, 20.0, 460.0, 33.0 ],
					"text": "ICST DSP Library for Max"
				}
			},
			{
				"box": {
					"id": "obj-2",
					"linecount": 2,
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 28.0, 56.0, 800.0, 33.0 ],
					"text": "Max 8/9 externals (v0.2.0) wrapping ZHdK-ICST/icst-dsplib (v1.3.2) via Cycling '74 min-api.\nClick any launcher button below to open that external's interactive .maxhelp patch."
				}
			},
			{
				"box": {
					"fontface": 1,
					"id": "obj-3",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 28.0, 108.0, 210.0, 20.0 ],
					"text": "External Help Patch"
				}
			},
			{
				"box": {
					"fontface": 1,
					"id": "obj-4",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 260.0, 108.0, 560.0, 20.0 ],
					"text": "Description & Musical Applications"
				}
			},
			{
				"box": {
					"bgcolor": [ 0.15, 0.38, 0.62, 1.0 ],
					"fontface": 1,
					"id": "obj-5",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 28.0, 140.0, 215.0, 22.0 ],
					"text": "load icst_vdelay~.maxhelp",
					"textcolor": [ 0.98, 0.98, 0.98, 1.0 ]
				}
			},
			{
				"box": {
					"id": "obj-6",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 260.0, 141.0, 570.0, 20.0 ],
					"text": "icst_vdelay~ — Fractional allpass delay with smooth gliding (chorus, vibrato, Doppler, tuned comb)."
				}
			},
			{
				"box": {
					"bgcolor": [ 0.15, 0.38, 0.62, 1.0 ],
					"fontface": 1,
					"id": "obj-7",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 28.0, 182.0, 215.0, 22.0 ],
					"text": "load icst_delay~.maxhelp",
					"textcolor": [ 0.98, 0.98, 0.98, 1.0 ]
				}
			},
			{
				"box": {
					"id": "obj-8",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 260.0, 183.0, 570.0, 20.0 ],
					"text": "icst_delay~ — Integer-sample delay with clickless, Doppler-free 3-stage switching (configurable zlevel)."
				}
			},
			{
				"box": {
					"bgcolor": [ 0.15, 0.38, 0.62, 1.0 ],
					"fontface": 1,
					"id": "obj-9",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 28.0, 224.0, 215.0, 22.0 ],
					"text": "load icst_f0~.maxhelp",
					"textcolor": [ 0.98, 0.98, 0.98, 1.0 ]
				}
			},
			{
				"box": {
					"id": "obj-10",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 260.0, 225.0, 570.0, 20.0 ],
					"text": "icst_f0~ — Real-time pitch & tonality tracker (yin, cs_biased, mcleod, cs autocorrelation methods)."
				}
			},
			{
				"box": {
					"bgcolor": [ 0.15, 0.38, 0.62, 1.0 ],
					"fontface": 1,
					"id": "obj-11",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 28.0, 266.0, 215.0, 22.0 ],
					"text": "load icst_hilbert~.maxhelp",
					"textcolor": [ 0.98, 0.98, 0.98, 1.0 ]
				}
			},
			{
				"box": {
					"id": "obj-12",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 260.0, 267.0, 570.0, 20.0 ],
					"text": "icst_hilbert~ — Wideband 90-deg Hilbert phase splitter (~76 dB SSB rejection, pseudo-stereo)."
				}
			},
			{
				"box": {
					"bgcolor": [ 0.15, 0.38, 0.62, 1.0 ],
					"fontface": 1,
					"id": "obj-15",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 28.0, 308.0, 215.0, 22.0 ],
					"text": "load icst_lpc_analyze~.maxhelp",
					"textcolor": [ 0.98, 0.98, 0.98, 1.0 ]
				}
			},
			{
				"box": {
					"id": "obj-16",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 260.0, 309.0, 570.0, 20.0 ],
					"text": "icst_lpc_analyze~ — Real-time LPC spectral envelope (LSF / lattice) & residual analyzer."
				}
			},
			{
				"box": {
					"bgcolor": [ 0.15, 0.38, 0.62, 1.0 ],
					"fontface": 1,
					"id": "obj-17",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 28.0, 350.0, 215.0, 22.0 ],
					"text": "load icst_lpc_synth~.maxhelp",
					"textcolor": [ 0.98, 0.98, 0.98, 1.0 ]
				}
			},
			{
				"box": {
					"id": "obj-18",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 260.0, 351.0, 570.0, 20.0 ],
					"text": "icst_lpc_synth~ — Gliding LSF / lattice LPC resynthesizer with freeze & vowel morphing."
				}
			},
			{
				"box": {
					"bgcolor": [ 0.15, 0.38, 0.62, 1.0 ],
					"fontface": 1,
					"id": "obj-19",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 28.0, 392.0, 215.0, 22.0 ],
					"text": "load icst_nlms~.maxhelp",
					"textcolor": [ 0.98, 0.98, 0.98, 1.0 ]
				}
			},
			{
				"box": {
					"id": "obj-20",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 260.0, 393.0, 570.0, 20.0 ],
					"text": "icst_nlms~ — Adaptive FIR NLMS filter (up to 1024 taps) for SysID, interference cancellation & ALE."
				}
			},
			{
				"box": {
					"id": "obj-13",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 28.0, 444.0, 55.0, 22.0 ],
					"text": "pcontrol"
				}
			},
			{
				"box": {
					"id": "obj-14",
					"linecount": 2,
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 28.0, 484.0, 800.0, 33.0 ],
					"text": "Shared diagnostics: all externals support @verbose 1 (control-thread logging) and the status message (one-line DSP summary).\nRepository & documentation: https://github.com/ZHdK-ICST/icst-dsplib-max"
				}
			}
		],
		"lines": [
			{
				"patchline": {
					"destination": [ "obj-13", 0 ],
					"source": [ "obj-5", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-13", 0 ],
					"source": [ "obj-7", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-13", 0 ],
					"source": [ "obj-9", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-13", 0 ],
					"source": [ "obj-11", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-13", 0 ],
					"source": [ "obj-15", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-13", 0 ],
					"source": [ "obj-17", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-13", 0 ],
					"source": [ "obj-19", 0 ]
				}
			}
		],
		"autosave": 0
	}
}
