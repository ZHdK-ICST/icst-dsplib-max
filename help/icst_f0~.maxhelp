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
		"rect": [ 80.0, 60.0, 980.0, 770.0 ],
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
					"patching_rect": [ 24.0, 14.0, 220.0, 33.0 ],
					"text": "icst_f0~"
				}
			},
			{
				"box": {
					"id": "obj-2",
					"linecount": 2,
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 24.0, 48.0, 900.0, 33.0 ],
					"text": "Real-time fundamental frequency (pitch) and tonality tracker (ICST DSP Library, icstdsp::AudioAnalysis::fundamental).\nOptional args: framesize (default 1024, [128..16384]), hopsize (default 256, [32..framesize]). Default method: yin."
				}
			},
			{
				"box": {
					"fontface": 1,
					"id": "obj-3",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 24.0, 92.0, 360.0, 20.0 ],
					"text": "1. Input Source (Stock Clips, Pure Sine, Missing-Fundamental, or Resonant Noise)"
				}
			},
			{
				"box": {
					"id": "obj-4",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 24.0, 116.0, 70.0, 22.0 ],
					"text": "loadmess 0"
				}
			},
			{
				"box": {
					"id": "obj-5",
					"maxclass": "live.tab",
					"num_lines_patching": 1,
					"num_lines_presentation": 1,
					"numinlets": 1,
					"numoutlets": 3,
					"outlettype": [ "", "", "float" ],
					"parameter_enable": 1,
					"patching_rect": [ 24.0, 144.0, 500.0, 24.0 ],
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_enum": [ "1. Stock Clips", "2. Pure Sine", "3. Missing-Fund (2f+3f+4f)", "4. Resonant Noise" ],
							"parameter_initial": [ 0.0 ],
							"parameter_initial_enable": 1,
							"parameter_longname": "Input Source",
							"parameter_mmax": 3,
							"parameter_shortname": "Source",
							"parameter_type": 2,
							"parameter_unitstyle": 9
						}
					},
					"varname": "source_tab"
				}
			},
			{
				"box": {
					"id": "obj-6",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "int" ],
					"patching_rect": [ 24.0, 176.0, 29.5, 22.0 ],
					"text": "+ 1"
				}
			},
			{
				"box": {
					"basictuning": 440,
					"clipheight": 28.0,
					"data": {
						"clips": [
							{
								"absolutepath": "cherokee.aif",
								"filename": "cherokee.aif",
								"filekind": "audiofile",
								"id": "u00000001",
								"loop": 1,
								"content_state": {
									"loop": 1
								}
							},
							{
								"absolutepath": "anton.aif",
								"filename": "anton.aif",
								"filekind": "audiofile",
								"id": "u00000002",
								"loop": 1,
								"content_state": {
									"loop": 1
								}
							},
							{
								"absolutepath": "cello-f2.aif",
								"filename": "cello-f2.aif",
								"filekind": "audiofile",
								"id": "u00000003",
								"loop": 1,
								"content_state": {
									"loop": 1
								}
							},
							{
								"absolutepath": "vibes-a1.aif",
								"filename": "vibes-a1.aif",
								"filekind": "audiofile",
								"id": "u00000004",
								"loop": 1,
								"content_state": {
									"loop": 1
								}
							}
						]
					},
					"followglobaltempo": 0,
					"formantcorrection": 0,
					"id": "obj-7",
					"maxclass": "playlist~",
					"mode": "basic",
					"numinlets": 1,
					"numoutlets": 5,
					"originallength": [ 0.0, "ticks" ],
					"originaltempo": 120.0,
					"outlettype": [ "signal", "signal", "signal", "", "dictionary" ],
					"parameter_enable": 0,
					"patching_rect": [ 68.0, 178.0, 200.0, 118.0 ],
					"pitchcorrection": 0,
					"quality": "basic",
					"timestretch": [ 0 ]
				}
			},
			{
				"box": {
					"id": "obj-8",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"outlettype": [ "", "float" ],
					"parameter_enable": 1,
					"patching_rect": [ 282.0, 178.0, 56.0, 48.0 ],
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_initial": [ 440.0 ],
							"parameter_initial_enable": 1,
							"parameter_longname": "Sine Freq (Hz)",
							"parameter_mmax": 1000.0,
							"parameter_mmin": 80.0,
							"parameter_shortname": "Sine Hz",
							"parameter_type": 0,
							"parameter_unitstyle": 3
						}
					},
					"varname": "test_osc_dial"
				}
			},
			{
				"box": {
					"format": 6,
					"id": "obj-9",
					"maxclass": "flonum",
					"maximum": 1000.0,
					"minimum": 80.0,
					"numdecimalplaces": 1,
					"numinlets": 1,
					"numoutlets": 2,
					"outlettype": [ "", "bang" ],
					"parameter_enable": 0,
					"patching_rect": [ 282.0, 232.0, 58.0, 22.0 ]
				}
			},
			{
				"box": {
					"id": "obj-10",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 282.0, 260.0, 66.0, 22.0 ],
					"text": "cycle~ 440."
				}
			},
			{
				"box": {
					"id": "obj-11",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 282.0, 288.0, 42.0, 22.0 ],
					"text": "*~ 0.3"
				}
			},
			{
				"box": {
					"id": "obj-46",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 366.0, 232.0, 44.0, 22.0 ],
					"text": "noise~"
				}
			},
			{
				"box": {
					"id": "obj-47",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"outlettype": [ "", "float" ],
					"parameter_enable": 1,
					"patching_rect": [ 400.0, 178.0, 56.0, 48.0 ],
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_initial": [ 440.0 ],
							"parameter_initial_enable": 1,
							"parameter_longname": "Reson Freq (Hz)",
							"parameter_mmax": 2000.0,
							"parameter_mmin": 100.0,
							"parameter_shortname": "Reson Hz",
							"parameter_type": 0,
							"parameter_unitstyle": 3
						}
					},
					"varname": "reson_freq_dial"
				}
			},
			{
				"box": {
					"id": "obj-48",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"outlettype": [ "", "float" ],
					"parameter_enable": 1,
					"patching_rect": [ 462.0, 178.0, 48.0, 48.0 ],
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_initial": [ 20.0 ],
							"parameter_initial_enable": 1,
							"parameter_longname": "Reson Q",
							"parameter_mmax": 60.0,
							"parameter_mmin": 2.0,
							"parameter_shortname": "Q",
							"parameter_type": 0,
							"parameter_unitstyle": 1
						}
					},
					"varname": "reson_q_dial"
				}
			},
			{
				"box": {
					"id": "obj-49",
					"maxclass": "newobj",
					"numinlets": 4,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 366.0, 260.0, 108.0, 22.0 ],
					"text": "reson~ 1. 440. 20."
				}
			},
			{
				"box": {
					"id": "obj-50",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 366.0, 288.0, 42.0, 22.0 ],
					"text": "*~ 0.4"
				}
			},
			{
				"box": {
					"id": "obj-62",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"outlettype": [ "", "float" ],
					"parameter_enable": 1,
					"patching_rect": [ 350.0, 178.0, 56.0, 48.0 ],
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_initial": [ 220.0 ],
							"parameter_initial_enable": 1,
							"parameter_longname": "Missing-Fund f0 (Hz)",
							"parameter_mmax": 400.0,
							"parameter_mmin": 100.0,
							"parameter_shortname": "MF f0",
							"parameter_type": 0,
							"parameter_unitstyle": 3
						}
					},
					"varname": "mf_f0_dial"
				}
			},
			{
				"box": {
					"id": "obj-63",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "float" ],
					"patching_rect": [ 350.0, 232.0, 32.0, 22.0 ],
					"text": "* 2."
				}
			},
			{
				"box": {
					"id": "obj-64",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "float" ],
					"patching_rect": [ 388.0, 232.0, 32.0, 22.0 ],
					"text": "* 3."
				}
			},
			{
				"box": {
					"id": "obj-65",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "float" ],
					"patching_rect": [ 426.0, 232.0, 32.0, 22.0 ],
					"text": "* 4."
				}
			},
			{
				"box": {
					"id": "obj-66",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 350.0, 260.0, 62.0, 22.0 ],
					"text": "cycle~ 440."
				}
			},
			{
				"box": {
					"id": "obj-67",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 388.0, 286.0, 62.0, 22.0 ],
					"text": "cycle~ 660."
				}
			},
			{
				"box": {
					"id": "obj-68",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 426.0, 312.0, 62.0, 22.0 ],
					"text": "cycle~ 880."
				}
			},
			{
				"box": {
					"id": "obj-69",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 350.0, 338.0, 42.0, 22.0 ],
					"text": "*~ 0.2"
				}
			},
			{
				"box": {
					"id": "obj-12",
					"maxclass": "newobj",
					"numinlets": 5,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 24.0, 358.0, 361.0, 22.0 ],
					"text": "selector~ 4 1"
				}
			},
			{
				"box": {
					"fontface": 1,
					"id": "obj-13",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 530.0, 92.0, 350.0, 20.0 ],
					"text": "2. Estimation Method, Threshold, Verbose & Status"
				}
			},
			{
				"box": {
					"id": "obj-14",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 530.0, 116.0, 70.0, 22.0 ],
					"text": "loadmess 3"
				}
			},
			{
				"box": {
					"id": "obj-15",
					"maxclass": "live.tab",
					"num_lines_patching": 1,
					"num_lines_presentation": 1,
					"numinlets": 1,
					"numoutlets": 3,
					"outlettype": [ "", "", "float" ],
					"parameter_enable": 1,
					"patching_rect": [ 530.0, 144.0, 320.0, 24.0 ],
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_enum": [ "mcleod", "cs", "cs_biased", "yin" ],
							"parameter_initial": [ 3.0 ],
							"parameter_initial_enable": 1,
							"parameter_longname": "Method",
							"parameter_mmax": 3,
							"parameter_shortname": "Method",
							"parameter_type": 2,
							"parameter_unitstyle": 9
						}
					},
					"varname": "method_tab"
				}
			},
			{
				"box": {
					"id": "obj-51",
					"linecount": 3,
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 530.0, 172.0, 430.0, 47.0 ],
					"text": "Note: mcleod/cs jumping to subharmonics on pure sines reflects ICST's unbiased global-max search (not a general claim about MPM). yin (default) & cs_biased favor shorter lags. tonality is an uncalibrated per-method score."
				}
			},
			{
				"box": {
					"id": "obj-44",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"outlettype": [ "", "" ],
					"patching_rect": [ 530.0, 210.0, 77.0, 22.0 ],
					"text": "route symbol"
				}
			},
			{
				"box": {
					"id": "obj-16",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 530.0, 238.0, 96.0, 22.0 ],
					"text": "prepend method"
				}
			},
			{
				"box": {
					"attr": "method",
					"id": "obj-45",
					"maxclass": "attrui",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"parameter_enable": 0,
					"patching_rect": [ 530.0, 270.0, 175.0, 22.0 ]
				}
			},
			{
				"box": {
					"id": "obj-17",
					"maxclass": "live.dial",
					"numinlets": 1,
					"numoutlets": 2,
					"outlettype": [ "", "float" ],
					"parameter_enable": 1,
					"patching_rect": [ 720.0, 210.0, 62.0, 48.0 ],
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_initial": [ 0.0 ],
							"parameter_initial_enable": 1,
							"parameter_longname": "Tonality Threshold",
							"parameter_mmax": 1.0,
							"parameter_mmin": 0.0,
							"parameter_shortname": "Threshold",
							"parameter_type": 0,
							"parameter_unitstyle": 1
						}
					},
					"varname": "threshold_dial"
				}
			},
			{
				"box": {
					"id": "obj-18",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 720.0, 264.0, 106.0, 22.0 ],
					"text": "prepend threshold"
				}
			},
			{
				"box": {
					"id": "obj-52",
					"maxclass": "toggle",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "int" ],
					"parameter_enable": 0,
					"patching_rect": [ 845.0, 210.0, 24.0, 24.0 ]
				}
			},
			{
				"box": {
					"id": "obj-53",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 873.0, 212.0, 70.0, 20.0 ],
					"text": "@verbose"
				}
			},
			{
				"box": {
					"id": "obj-54",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 845.0, 240.0, 96.0, 22.0 ],
					"text": "prepend verbose"
				}
			},
			{
				"box": {
					"id": "obj-55",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 845.0, 270.0, 44.0, 22.0 ],
					"text": "status"
				}
			},
			{
				"box": {
					"id": "obj-56",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 882.0, 271.0, 82.0, 20.0 ],
					"text": "Print Console"
				}
			},
			{
				"box": {
					"bgcolor": [ 0.15, 0.38, 0.62, 1.0 ],
					"color": [ 0.4, 0.72, 1.0, 1.0 ],
					"fontface": 1,
					"fontsize": 13.0,
					"id": "obj-20",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 2,
					"outlettype": [ "", "" ],
					"patching_rect": [ 450.0, 360.0, 155.0, 23.0 ],
					"text": "icst_f0~ 1024 256"
				}
			},
			{
				"box": {
					"fontface": 1,
					"id": "obj-21",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 450.0, 394.0, 250.0, 20.0 ],
					"text": "3. Pitch & Tonality Readouts"
				}
			},
			{
				"box": {
					"format": 6,
					"id": "obj-22",
					"maxclass": "flonum",
					"numdecimalplaces": 2,
					"numinlets": 1,
					"numoutlets": 2,
					"outlettype": [ "", "bang" ],
					"parameter_enable": 0,
					"patching_rect": [ 450.0, 422.0, 74.0, 22.0 ]
				}
			},
			{
				"box": {
					"id": "obj-23",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 528.0, 423.0, 90.0, 20.0 ],
					"text": "Frequency (Hz)"
				}
			},
			{
				"box": {
					"id": "obj-57",
					"maxclass": "newobj",
					"numinlets": 3,
					"numoutlets": 2,
					"outlettype": [ "float", "float" ],
					"patching_rect": [ 450.0, 454.0, 92.0, 22.0 ],
					"text": "split 1. 20000."
				}
			},
			{
				"box": {
					"id": "obj-24",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 450.0, 486.0, 34.0, 22.0 ],
					"text": "ftom"
				}
			},
			{
				"box": {
					"format": 6,
					"id": "obj-25",
					"maxclass": "flonum",
					"numdecimalplaces": 2,
					"numinlets": 1,
					"numoutlets": 2,
					"outlettype": [ "", "bang" ],
					"parameter_enable": 0,
					"patching_rect": [ 450.0, 514.0, 62.0, 22.0 ]
				}
			},
			{
				"box": {
					"id": "obj-26",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 516.0, 515.0, 250.0, 20.0 ],
					"text": "MIDI Note (use gating + hysteresis live)"
				}
			},
			{
				"box": {
					"format": 6,
					"id": "obj-27",
					"maxclass": "flonum",
					"numdecimalplaces": 3,
					"numinlets": 1,
					"numoutlets": 2,
					"outlettype": [ "", "bang" ],
					"parameter_enable": 0,
					"patching_rect": [ 680.0, 422.0, 62.0, 22.0 ]
				}
			},
			{
				"box": {
					"id": "obj-28",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 746.0, 423.0, 95.0, 20.0 ],
					"text": "Tonality (0 - 1)"
				}
			},
			{
				"box": {
					"floatoutput": 1,
					"id": "obj-29",
					"maxclass": "slider",
					"numinlets": 1,
					"numoutlets": 1,
					"orientation": 1,
					"outlettype": [ "" ],
					"parameter_enable": 0,
					"patching_rect": [ 680.0, 452.0, 160.0, 20.0 ],
					"size": 1.0
				}
			},
			{
				"box": {
					"fontface": 1,
					"id": "obj-30",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 450.0, 558.0, 390.0, 20.0 ],
					"text": "4. Stereo Monitoring — Left: Original | Right: Pitch-Follower Sine"
				}
			},
			{
				"box": {
					"id": "obj-31",
					"maxclass": "toggle",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "int" ],
					"parameter_enable": 0,
					"patching_rect": [ 450.0, 584.0, 24.0, 24.0 ]
				}
			},
			{
				"box": {
					"id": "obj-32",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 480.0, 586.0, 310.0, 20.0 ],
					"text": "Enable Right channel tracker sine (muted when f0 = 0 Hz)"
				}
			},
			{
				"box": {
					"id": "obj-58",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "int" ],
					"patching_rect": [ 340.0, 486.0, 32.0, 22.0 ],
					"text": "> 0."
				}
			},
			{
				"box": {
					"id": "obj-59",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 340.0, 514.0, 63.0, 22.0 ],
					"text": "pack 0. 20."
				}
			},
			{
				"box": {
					"id": "obj-60",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"outlettype": [ "signal", "bang" ],
					"patching_rect": [ 340.0, 542.0, 46.0, 22.0 ],
					"text": "line~ 0."
				}
			},
			{
				"box": {
					"id": "obj-33",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 240.0, 514.0, 66.0, 22.0 ],
					"text": "cycle~ 440."
				}
			},
			{
				"box": {
					"id": "obj-61",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 240.0, 550.0, 42.0, 22.0 ],
					"text": "*~"
				}
			},
			{
				"box": {
					"id": "obj-34",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 680.0, 486.0, 63.0, 22.0 ],
					"text": "pack 0. 20."
				}
			},
			{
				"box": {
					"id": "obj-35",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"outlettype": [ "signal", "bang" ],
					"patching_rect": [ 680.0, 514.0, 46.0, 22.0 ],
					"text": "line~ 0."
				}
			},
			{
				"box": {
					"id": "obj-36",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 240.0, 582.0, 42.0, 22.0 ],
					"text": "*~"
				}
			},
			{
				"box": {
					"id": "obj-37",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 240.0, 612.0, 49.0, 22.0 ],
					"text": "*~ 0.25"
				}
			},
			{
				"box": {
					"id": "obj-38",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 450.0, 614.0, 63.0, 22.0 ],
					"text": "pack 0. 20."
				}
			},
			{
				"box": {
					"id": "obj-39",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"outlettype": [ "signal", "bang" ],
					"patching_rect": [ 450.0, 642.0, 46.0, 22.0 ],
					"text": "line~ 0."
				}
			},
			{
				"box": {
					"id": "obj-40",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 240.0, 644.0, 42.0, 22.0 ],
					"text": "*~"
				}
			},
			{
				"box": {
					"id": "obj-42",
					"lastchannelcount": 0,
					"maxclass": "live.gain~",
					"numinlets": 2,
					"numoutlets": 5,
					"orientation": 1,
					"outlettype": [ "signal", "signal", "", "float", "list" ],
					"parameter_enable": 1,
					"patching_rect": [ 68.0, 686.0, 191.0, 47.0 ],
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_initial": [ -6.0 ],
							"parameter_initial_enable": 1,
							"parameter_longname": "live.gain~",
							"parameter_mmax": 6.0,
							"parameter_mmin": -70.0,
							"parameter_shortname": "L:Orig / R:F0",
							"parameter_type": 0,
							"parameter_unitstyle": 4
						}
					},
					"varname": "live.gain~"
				}
			},
			{
				"box": {
					"id": "obj-43",
					"maxclass": "ezdac~",
					"numinlets": 2,
					"numoutlets": 0,
					"patching_rect": [ 285.0, 686.0, 45.0, 45.0 ]
				}
			}
		],
		"lines": [
			{
				"patchline": {
					"destination": [ "obj-5", 0 ],
					"source": [ "obj-4", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-6", 0 ],
					"source": [ "obj-5", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-12", 0 ],
					"source": [ "obj-6", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-12", 1 ],
					"source": [ "obj-7", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-9", 0 ],
					"source": [ "obj-8", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-10", 0 ],
					"source": [ "obj-9", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-11", 0 ],
					"source": [ "obj-10", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-12", 2 ],
					"source": [ "obj-11", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-49", 0 ],
					"source": [ "obj-46", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-49", 2 ],
					"source": [ "obj-47", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-49", 3 ],
					"source": [ "obj-48", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-50", 0 ],
					"source": [ "obj-49", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-63", 0 ],
					"source": [ "obj-62", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-64", 0 ],
					"source": [ "obj-62", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-65", 0 ],
					"source": [ "obj-62", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-66", 0 ],
					"source": [ "obj-63", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-67", 0 ],
					"source": [ "obj-64", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-68", 0 ],
					"source": [ "obj-65", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-69", 0 ],
					"source": [ "obj-66", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-69", 0 ],
					"source": [ "obj-67", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-69", 0 ],
					"source": [ "obj-68", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-12", 3 ],
					"source": [ "obj-69", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-12", 4 ],
					"source": [ "obj-50", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-20", 0 ],
					"source": [ "obj-12", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-42", 0 ],
					"source": [ "obj-12", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-15", 0 ],
					"source": [ "obj-14", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-44", 0 ],
					"source": [ "obj-15", 1 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-16", 0 ],
					"source": [ "obj-44", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-16", 0 ],
					"source": [ "obj-44", 1 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-20", 0 ],
					"source": [ "obj-16", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-20", 0 ],
					"source": [ "obj-45", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-18", 0 ],
					"source": [ "obj-17", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-20", 0 ],
					"source": [ "obj-18", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-54", 0 ],
					"source": [ "obj-52", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-20", 0 ],
					"source": [ "obj-54", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-20", 0 ],
					"source": [ "obj-55", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-22", 0 ],
					"source": [ "obj-20", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-57", 0 ],
					"source": [ "obj-20", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-58", 0 ],
					"source": [ "obj-20", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-24", 0 ],
					"source": [ "obj-57", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-33", 0 ],
					"source": [ "obj-57", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-25", 0 ],
					"source": [ "obj-24", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-59", 0 ],
					"source": [ "obj-58", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-60", 0 ],
					"source": [ "obj-59", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-61", 0 ],
					"source": [ "obj-33", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-61", 1 ],
					"source": [ "obj-60", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-27", 0 ],
					"source": [ "obj-20", 1 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-29", 0 ],
					"source": [ "obj-20", 1 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-34", 0 ],
					"source": [ "obj-20", 1 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-35", 0 ],
					"source": [ "obj-34", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-36", 0 ],
					"source": [ "obj-61", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-36", 1 ],
					"source": [ "obj-35", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-37", 0 ],
					"source": [ "obj-36", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-38", 0 ],
					"source": [ "obj-31", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-39", 0 ],
					"source": [ "obj-38", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-40", 0 ],
					"source": [ "obj-37", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-40", 1 ],
					"source": [ "obj-39", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-42", 1 ],
					"source": [ "obj-40", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-43", 0 ],
					"source": [ "obj-42", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-43", 1 ],
					"source": [ "obj-42", 1 ]
				}
			}
		],
		"autosave": 0
	}
}
