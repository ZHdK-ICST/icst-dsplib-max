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
		"rect": [ 100.0, 80.0, 780.0, 620.0 ],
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
					"text": "icst_delay~"
				}
			},
			{
				"box": {
					"id": "obj-2",
					"linecount": 2,
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 24.0, 50.0, 720.0, 33.0 ],
					"text": "Integer-sample delay line with automatic 20 ms crossfade on delay-time changes (ICST DSP Library, icstdsp::Delay).\nOptional arg: maxdelay in ms (default 1000.0, range [1.0, 60000.0]). Clickless, pitch-shift-free discrete delay switching."
				}
			},
			{
				"box": {
					"fontface": 1,
					"id": "obj-3",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 24.0, 98.0, 260.0, 20.0 ],
					"text": "1. Audio Source (click a clip to loop)"
				}
			},
			{
				"box": {
					"basictuning": 440,
					"clipheight": 28.0,
					"data": {
						"clips": [
							{
								"absolutepath": "drumLoop.aif",
								"filename": "drumLoop.aif",
								"filekind": "audiofile",
								"id": "u00000001",
								"loop": 1,
								"content_state": {
									"loop": 1
								}
							},
							{
								"absolutepath": "jongly.aif",
								"filename": "jongly.aif",
								"filekind": "audiofile",
								"id": "u00000002",
								"loop": 1,
								"content_state": {
									"loop": 1
								}
							},
							{
								"absolutepath": "cherokee.aif",
								"filename": "cherokee.aif",
								"filekind": "audiofile",
								"id": "u00000003",
								"loop": 1,
								"content_state": {
									"loop": 1
								}
							},
							{
								"absolutepath": "anton.aif",
								"filename": "anton.aif",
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
					"id": "obj-4",
					"maxclass": "playlist~",
					"mode": "basic",
					"numinlets": 1,
					"numoutlets": 5,
					"originallength": [ 0.0, "ticks" ],
					"originaltempo": 120.0,
					"outlettype": [ "signal", "signal", "signal", "", "dictionary" ],
					"parameter_enable": 0,
					"patching_rect": [ 24.0, 124.0, 250.0, 118.0 ],
					"pitchcorrection": 0,
					"quality": "basic",
					"timestretch": [ 0 ]
				}
			},
			{
				"box": {
					"fontface": 1,
					"id": "obj-5",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 330.0, 98.0, 340.0, 20.0 ],
					"text": "2. Discrete Delay Time (ms) — Click to Jump Cleanly"
				}
			},
			{
				"box": {
					"id": "obj-6",
					"linecount": 3,
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 330.0, 122.0, 410.0, 47.0 ],
					"text": "Unlike native delay~ (which clicks on sudden jumps) or icst_vdelay~ (which glides with Doppler pitch-shift), icst_delay~ crossfades smoothly over 20 ms without pitch artifacts."
				}
			},
			{
				"box": {
					"id": "obj-7",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 330.0, 182.0, 42.0, 22.0 ],
					"text": "25."
				}
			},
			{
				"box": {
					"id": "obj-8",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 382.0, 182.0, 46.0, 22.0 ],
					"text": "100."
				}
			},
			{
				"box": {
					"id": "obj-9",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 438.0, 182.0, 46.0, 22.0 ],
					"text": "250."
				}
			},
			{
				"box": {
					"id": "obj-10",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 494.0, 182.0, 46.0, 22.0 ],
					"text": "500."
				}
			},
			{
				"box": {
					"id": "obj-11",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 548.0, 183.0, 140.0, 20.0 ],
					"text": "Preset jumps (ms)"
				}
			},
			{
				"box": {
					"id": "obj-12",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 330.0, 220.0, 82.0, 22.0 ],
					"text": "loadmess 100."
				}
			},
			{
				"box": {
					"format": 6,
					"id": "obj-13",
					"maxclass": "flonum",
					"maximum": 1000.0,
					"minimum": 0.0,
					"numdecimalplaces": 1,
					"numinlets": 1,
					"numoutlets": 2,
					"outlettype": [ "", "bang" ],
					"parameter_enable": 0,
					"patching_rect": [ 330.0, 254.0, 68.0, 22.0 ]
				}
			},
			{
				"box": {
					"id": "obj-14",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 404.0, 255.0, 160.0, 20.0 ],
					"text": "Delay time (0..1000 ms)"
				}
			},
			{
				"box": {
					"id": "obj-15",
					"maxclass": "message",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 140.0, 276.0, 36.0, 22.0 ],
					"text": "clear"
				}
			},
			{
				"box": {
					"bgcolor": [ 0.15, 0.38, 0.62, 1.0 ],
					"color": [ 0.4, 0.72, 1.0, 1.0 ],
					"fontface": 1,
					"fontsize": 13.0,
					"id": "obj-16",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 190.0, 316.0, 159.0, 23.0 ],
					"text": "icst_delay~ 1000"
				}
			},
			{
				"box": {
					"fontface": 1,
					"id": "obj-17",
					"maxclass": "comment",
					"numinlets": 1,
					"numoutlets": 0,
					"patching_rect": [ 380.0, 366.0, 210.0, 20.0 ],
					"text": "3. Dry / Wet Mix & Output"
				}
			},
			{
				"box": {
					"id": "obj-18",
					"maxclass": "newobj",
					"numinlets": 1,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 380.0, 390.0, 70.0, 22.0 ],
					"text": "loadmess 1"
				}
			},
			{
				"box": {
					"id": "obj-19",
					"maxclass": "live.tab",
					"num_lines_patching": 1,
					"num_lines_presentation": 1,
					"numinlets": 1,
					"numoutlets": 3,
					"outlettype": [ "", "", "float" ],
					"parameter_enable": 1,
					"patching_rect": [ 380.0, 418.0, 300.0, 24.0 ],
					"saved_attribute_attributes": {
						"valueof": {
							"parameter_enum": [ "0% (Dry)", "50% (Mix)", "100% (Wet)" ],
							"parameter_initial": [ 1.0 ],
							"parameter_initial_enable": 1,
							"parameter_longname": "Dry/Wet Mix",
							"parameter_mmax": 2,
							"parameter_shortname": "Mix",
							"parameter_type": 2,
							"parameter_unitstyle": 9
						}
					},
					"varname": "dry_wet_tab"
				}
			},
			{
				"box": {
					"id": "obj-20",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "float" ],
					"patching_rect": [ 380.0, 450.0, 39.0, 22.0 ],
					"text": "* 0.5"
				}
			},
			{
				"box": {
					"id": "obj-21",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "" ],
					"patching_rect": [ 380.0, 478.0, 63.0, 22.0 ],
					"text": "pack 0. 15."
				}
			},
			{
				"box": {
					"id": "obj-22",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 2,
					"outlettype": [ "signal", "bang" ],
					"patching_rect": [ 380.0, 506.0, 55.0, 22.0 ],
					"text": "line~ 0.5"
				}
			},
			{
				"box": {
					"id": "obj-23",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 290.0, 450.0, 42.0, 22.0 ],
					"text": "!-~ 1."
				}
			},
			{
				"box": {
					"id": "obj-24",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 24.0, 450.0, 42.0, 22.0 ],
					"text": "*~"
				}
			},
			{
				"box": {
					"id": "obj-25",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 190.0, 450.0, 42.0, 22.0 ],
					"text": "*~"
				}
			},
			{
				"box": {
					"id": "obj-26",
					"maxclass": "newobj",
					"numinlets": 2,
					"numoutlets": 1,
					"outlettype": [ "signal" ],
					"patching_rect": [ 100.0, 492.0, 42.0, 22.0 ],
					"text": "+~"
				}
			},
			{
				"box": {
					"id": "obj-27",
					"lastchannelcount": 0,
					"maxclass": "live.gain~",
					"numinlets": 2,
					"numoutlets": 5,
					"orientation": 1,
					"outlettype": [ "signal", "signal", "", "float", "list" ],
					"parameter_enable": 1,
					"patching_rect": [ 100.0, 528.0, 140.0, 47.0 ],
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
					"id": "obj-28",
					"maxclass": "ezdac~",
					"numinlets": 2,
					"numoutlets": 0,
					"patching_rect": [ 265.0, 528.0, 45.0, 45.0 ]
				}
			}
		],
		"lines": [
			{
				"patchline": {
					"destination": [ "obj-16", 0 ],
					"source": [ "obj-4", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-24", 0 ],
					"source": [ "obj-4", 0 ]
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
					"source": [ "obj-8", 0 ]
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
					"source": [ "obj-10", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-13", 0 ],
					"source": [ "obj-12", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-16", 1 ],
					"source": [ "obj-13", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-16", 0 ],
					"source": [ "obj-15", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-25", 0 ],
					"source": [ "obj-16", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-19", 0 ],
					"source": [ "obj-18", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-20", 0 ],
					"source": [ "obj-19", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-21", 0 ],
					"source": [ "obj-20", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-22", 0 ],
					"source": [ "obj-21", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-25", 1 ],
					"source": [ "obj-22", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-23", 0 ],
					"source": [ "obj-22", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-24", 1 ],
					"source": [ "obj-23", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-26", 0 ],
					"source": [ "obj-24", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-26", 1 ],
					"source": [ "obj-25", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-27", 0 ],
					"source": [ "obj-26", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-27", 1 ],
					"source": [ "obj-26", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-28", 0 ],
					"source": [ "obj-27", 0 ]
				}
			},
			{
				"patchline": {
					"destination": [ "obj-28", 1 ],
					"source": [ "obj-27", 1 ]
				}
			}
		],
		"autosave": 0
	}
}
