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
		"rect": [ 100.0, 80.0, 860.0, 720.0 ],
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
					"patching_rect": [ 24.0, 16.0, 220.0, 33.0 ],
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
					"patching_rect": [ 24.0, 50.0, 800.0, 33.0 ],
					"text": "Real-time fundamental frequency (pitch) and tonality tracker (ICST DSP Library, icstdsp::AudioAnalysis::fundamental).\nOptional args: framesize (default 1024, [128..16384]), hopsize (default 256, [32..framesize])."
				}
			},
			{
				"box": {
					"fontface": 1,
					"id": "obj-3",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 24.0, 96.0, 290.0, 20.0 ],
					"text": "1. Input Source (Stock Clips or Test Oscillator)"
				}
			},
			{
				"box": {
					"id": "obj-4",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 24.0, 120.0, 70.0, 22.0 ],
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
					"patching_rect": [ 24.0, 148.0, 310.0, 24.0 ],
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_enum": [ "1. Stock Audio Clips", "2. Test Oscillator (cycle~)" ],
							"parameter_initial": [ 0.0 ],
							"parameter_initial_enable": 1,
							"parameter_longname": "Input Source",
							"parameter_mmax": 1,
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
					"patching_rect": [ 24.0, 180.0, 29.5, 22.0 ],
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
					"patching_rect": [ 68.0, 182.0, 230.0, 118.0 ],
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
					"patching_rect": [ 320.0, 182.0, 62.0, 48.0 ],
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_initial": [ 440.0 ],
							"parameter_initial_enable": 1,
							"parameter_longname": "Test Freq (Hz)",
							"parameter_mmax": 1000.0,
							"parameter_mmin": 80.0,
							"parameter_shortname": "Test Hz",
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
					"patching_rect": [ 320.0, 236.0, 62.0, 22.0 ]
				}
			},
			{
				"box": {
					"id": "obj-10",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 320.0, 264.0, 66.0, 22.0 ],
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
					"patching_rect": [ 320.0, 292.0, 42.0, 22.0 ],
					"text": "*~ 0.3"
				}
			},
			{
				"box": {
					"id": "obj-12",
					"maxclass": "newobj",
					"numinlets": 3,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 24.0, 326.0, 315.0, 22.0 ],
					"text": "selector~ 2 1"
				}
			},
			{
				"box": {
					"fontface": 1,
					"id": "obj-13",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 430.0, 96.0, 280.0, 20.0 ],
					"text": "2. Estimation Method & Tonality Threshold"
				}
			},
			{
				"box": {
					"id": "obj-14",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 430.0, 120.0, 70.0, 22.0 ],
					"text": "loadmess 0"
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
					"patching_rect": [ 430.0, 148.0, 320.0, 24.0 ],
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_enum": [ "mcleod", "cs", "cs_biased", "yin" ],
							"parameter_initial": [ 0.0 ],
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
					"id": "obj-44",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"outlettype": [ "", "" ],
					"patching_rect": [ 430.0, 180.0, 77.0, 22.0 ],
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
					"patching_rect": [ 430.0, 210.0, 96.0, 22.0 ],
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
					"patching_rect": [ 430.0, 290.0, 185.0, 22.0 ]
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
					"patching_rect": [ 560.0, 182.0, 62.0, 48.0 ],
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
					"patching_rect": [ 560.0, 238.0, 106.0, 22.0 ],
					"text": "prepend threshold"
				}
			},
			{
				"box": {
					"id": "obj-19",
					"linecount": 2,
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 630.0, 190.0, 190.0, 33.0 ],
					"text": "Gate unvoiced frames:\nf0 = 0 Hz when tonality < threshold"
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
					"patching_rect": [ 380.0, 356.0, 155.0, 23.0 ],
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
					"patching_rect": [ 380.0, 392.0, 250.0, 20.0 ],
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
					"patching_rect": [ 380.0, 420.0, 74.0, 22.0 ]
				}
			},
			{
				"box": {
					"id": "obj-23",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 458.0, 421.0, 90.0, 20.0 ],
					"text": "Frequency (Hz)"
				}
			},
			{
				"box": {
					"id": "obj-24",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 410.0, 452.0, 34.0, 22.0 ],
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
					"patching_rect": [ 410.0, 480.0, 62.0, 22.0 ]
				}
			},
			{
				"box": {
					"id": "obj-26",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 476.0, 481.0, 72.0, 20.0 ],
					"text": "MIDI Note"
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
					"patching_rect": [ 570.0, 420.0, 62.0, 22.0 ]
				}
			},
			{
				"box": {
					"id": "obj-28",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 636.0, 421.0, 95.0, 20.0 ],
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
					"patching_rect": [ 570.0, 450.0, 160.0, 20.0 ],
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
					"patching_rect": [ 380.0, 520.0, 240.0, 20.0 ],
					"text": "4. Optional Pitch-Follower Monitor"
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
					"patching_rect": [ 380.0, 546.0, 24.0, 24.0 ]
				}
			},
			{
				"box": {
					"id": "obj-32",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 408.0, 548.0, 260.0, 20.0 ],
					"text": "Hear tracking sine (cycle~ gated by tonality)"
				}
			},
			{
				"box": {
					"id": "obj-33",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 260.0, 514.0, 43.0, 22.0 ],
					"text": "cycle~"
				}
			},
			{
				"box": {
					"id": "obj-34",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 570.0, 480.0, 63.0, 22.0 ],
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
					"patching_rect": [ 570.0, 508.0, 46.0, 22.0 ],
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
					"patching_rect": [ 260.0, 548.0, 42.0, 22.0 ],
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
					"patching_rect": [ 260.0, 578.0, 49.0, 22.0 ],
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
					"patching_rect": [ 380.0, 578.0, 63.0, 22.0 ],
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
					"patching_rect": [ 380.0, 606.0, 46.0, 22.0 ],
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
					"patching_rect": [ 260.0, 610.0, 42.0, 22.0 ],
					"text": "*~"
				}
			},
			{
				"box": {
					"id": "obj-41",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 68.0, 610.0, 42.0, 22.0 ],
					"text": "+~"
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
					"patching_rect": [ 68.0, 650.0, 140.0, 47.0 ],
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_initial": [ -6.0 ],
							"parameter_initial_enable": 1,
							"parameter_longname": "live.gain~",
							"parameter_mmax": 6.0,
							"parameter_mmin": -70.0,
							"parameter_shortname": "Output",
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
					"patching_rect": [ 235.0, 650.0, 45.0, 45.0 ]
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
					"destination": [ "obj-20", 0 ],
					"source": [ "obj-12", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-41", 0 ],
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
					"destination": [ "obj-22", 0 ],
					"source": [ "obj-20", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-24", 0 ],
					"source": [ "obj-20", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-33", 0 ],
					"source": [ "obj-20", 0 ]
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
					"source": [ "obj-33", 0 ]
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
					"destination": [ "obj-41", 1 ],
					"source": [ "obj-40", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-42", 0 ],
					"source": [ "obj-41", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-42", 1 ],
					"source": [ "obj-41", 0 ]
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
