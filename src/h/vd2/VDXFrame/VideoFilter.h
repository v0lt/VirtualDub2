// VDXFrame - Helper library for VirtualDub plugins
//
// Copyright (C) 2008 Avery Lee
// Copyright (C) 2016-2018 Anton Shekhovtsov
// Copyright (C) 2024-2026 v0lt
//
// SPDX-License-Identifier: Zlib
//

#ifndef f_VD2_VDXFRAME_VIDEOFILTER_H
#define f_VD2_VDXFRAME_VIDEOFILTER_H

#include <stdlib.h>
#include <stddef.h>
#include <new>

#include <vd2/plugin/vdvideofilt.h>

///////////////////////////////////////////////////////////////////////////
///	\class VDXVideoFilter
///
///	This class handles most of the grimy work of creating the interface
///	between your filter and VirtualDub.
///
class VDXVideoFilter {
public:
	VDXVideoFilter();
	virtual ~VDXVideoFilter();

	void SetHooks(VDXFilterActivation *fa, const VDXFilterFunctions *ff);

	// linkage routines

	virtual bool Init();
	virtual uint32 GetParams()=0;
	virtual void Start();
	virtual void Run();
	virtual void End();
	virtual bool Configure(VDXHWND hwnd);
	virtual void GetSettingString(char *buf, int maxlen);
	virtual void GetScriptString(char *buf, int maxlen);
	virtual int Serialize(char *buf, int maxbuf);
	virtual int Deserialize(const char *buf, int maxbuf);
	virtual sint64 Prefetch(sint64 frame);
	virtual bool Prefetch2(sint64 frame, IVDXVideoPrefetcher *prefetcher);

	virtual void StartAccel(IVDXAContext *vdxa);
	virtual void RunAccel(IVDXAContext *vdxa);
	virtual void StopAccel(IVDXAContext *vdxa);

	virtual bool OnEvent(uint32 event, const void *eventData);
	virtual bool OnInvalidateCaches();

	virtual uint32 GetFilterModParams(){ return 0; }

	static void __cdecl FilterDeinit   (VDXFilterActivation *fa, const VDXFilterFunctions *ff);
	static int  __cdecl FilterRun      (const VDXFilterActivation *fa, const VDXFilterFunctions *ff);
	static long __cdecl FilterParam    (VDXFilterActivation *fa, const VDXFilterFunctions *ff);
	static int  __cdecl FilterConfig   (VDXFilterActivation *fa, const VDXFilterFunctions *ff, VDXHWND hWnd);
	static int  __cdecl FilterStart    (VDXFilterActivation *fa, const VDXFilterFunctions *ff);
	static int  __cdecl FilterEnd      (VDXFilterActivation *fa, const VDXFilterFunctions *ff);
	static void __cdecl FilterString   (const VDXFilterActivation *fa, const VDXFilterFunctions *ff, char *buf);
	static bool __cdecl FilterScriptStr(VDXFilterActivation *fa, const VDXFilterFunctions *, char *, int);
	static void __cdecl FilterString2  (const VDXFilterActivation *fa, const VDXFilterFunctions *ff, char *buf, int maxlen);
	static int  __cdecl FilterSerialize    (VDXFilterActivation *fa, const VDXFilterFunctions *ff, char *buf, int maxbuf);
	static void __cdecl FilterDeserialize  (VDXFilterActivation *fa, const VDXFilterFunctions *ff, const char *buf, int maxbuf);
	static sint64 __cdecl FilterPrefetch(const VDXFilterActivation *fa, const VDXFilterFunctions *ff, sint64 frame);
	static bool __cdecl FilterPrefetch2(const VDXFilterActivation *fa, const VDXFilterFunctions *ff, sint64 frame, IVDXVideoPrefetcher *prefetcher);
	static void __cdecl FilterAccelRun(const VDXFilterActivation *fa, const VDXFilterFunctions *ff);
	static bool __cdecl FilterEvent(const VDXFilterActivation *fa, const VDXFilterFunctions *ff, uint32 event, const void *eventData);

	static bool StaticAbout(VDXHWND parent);
	static bool StaticConfigure(VDXHWND parent);

	static void __cdecl FilterModActivate(FilterModActivation *fma, const VDXFilterFunctions *ff);
	static long __cdecl FilterModParam(VDXFilterActivation *fa, const VDXFilterFunctions *ff);

	// member variables
	VDXFilterActivation *fa;
	FilterModActivation *fma;
	const VDXFilterFunctions *ff;

	static const VDXScriptFunctionDef sScriptMethods[];

	enum InputCountDefaults {
		kMinInputCount = 1,
		kMaxInputCount = 1
	};

	static void SetAPIVersion(uint32 apiVersion);
	static void SetFilterModVersion(uint32 version);

protected:
	void SafePrintf(char *buf, int maxbuf, const char *format, ...);

	static uint32 sAPIVersion;
	static uint32 FilterModVersion;

public:

	//---------------------------------------------------------------------
	// Helper functions. Using these is safe for any host version.

	// remove details such as colorspace to help avoid insane switch statements
	vd2::VDXPixmapFormat ExtractBaseFormat(sint32 format);

	// extract details from legacy pixmap or from extended pixmap, based on what is available
	vd2::ColorSpaceMode ExtractColorSpace(const VDXFBitmap* bitmap);
	vd2::ColorRangeMode ExtractColorRange(const VDXFBitmap* bitmap);
	vd2::FieldOrderMode ExtractFieldOrder(const VDXFBitmap* bitmap);

	vd2::ColorSpaceMode ExtractColorSpace(sint32 format);
	vd2::ColorRangeMode ExtractColorRange(sint32 format);
	vd2::FieldOrderMode ExtractFieldOrder(sint32 format);

	int ExtractWidth2(sint32 format, sint32 w);
	int ExtractHeight2(sint32 format, sint32 h);
};

///////////////////////////////////////////////////////////////////////////
// Script method support
//
// To declare a Config() script method, add
//
//	VDXVF_DECLARE_SCRIPT_METHODS()
//
// to the public portion of your class definition, and then add a method
// table at namespace scope:
//
//	VDXVF_BEGIN_SCRIPT_METHODS(YUVTransformFilter)
//	VDXVF_DEFINE_SCRIPT_METHOD(YUVTransformFilter, ScriptConfig, "iii")
//	VDXVF_END_SCRIPT_METHODS()
//
// Use VDXVF_DEFINE_SCRIPT_METHOD() for the first method, and then
// VDXVF_DEFINE_SCRIPT_METHOD2() for any overloads.

#define VDXVF_DECLARE_SCRIPT_METHODS()	static const VDXScriptFunctionDef sScriptMethods[]

#define VDXVF_BEGIN_SCRIPT_METHODS(klass) const VDXScriptFunctionDef klass::sScriptMethods[] = {
#define VDXVF_DEFINE_SCRIPT_METHOD(klass, method, args) { (VDXScriptFunctionPtr)VDXVideoFilterScriptAdapter<klass, &klass::method>::AdaptFn, "Config", "0" args },
#define VDXVF_DEFINE_SCRIPT_METHOD2(klass, method, args) { (VDXScriptFunctionPtr)VDXVideoFilterScriptAdapter<klass, &klass::method>::AdaptFn, NULL, "0" args },
#define VDXVF_END_SCRIPT_METHODS() { NULL } };

extern char VDXVideoFilterConfigureOverloadTest(bool (VDXVideoFilter::*)(VDXHWND));
extern double VDXVideoFilterConfigureOverloadTest(...);
extern char VDXVideoFilterPrefetchOverloadTest(sint64 (VDXVideoFilter::*)(sint64));
extern double VDXVideoFilterPrefetchOverloadTest(...);
extern char VDXVideoFilterPrefetch2OverloadTest(bool (VDXVideoFilter::*)(sint64, IVDXVideoPrefetcher *));
extern double VDXVideoFilterPrefetch2OverloadTest(...);
extern char VDXVideoFilterAccelRunOverloadTest(bool (VDXVideoFilter::*)(IVDXAContext *));
extern double VDXVideoFilterAccelRunOverloadTest(...);

template<class T, void (T::*T_Method)(IVDXScriptInterpreter *, const VDXScriptValue *, int)>
class VDXVideoFilterScriptAdapter
{
public:
	static void AdaptFn(IVDXScriptInterpreter *isi, void *fa0, const VDXScriptValue *argv, int argc) {
		VDXFilterActivation *fa = (VDXFilterActivation *)fa0;
		VDXVideoFilter *base = *(VDXVideoFilter **)fa->filter_data;
		(static_cast<T *>(base)->*T_Method)(isi, argv, argc);
	}
};

template<class T>
class VDXVideoFilterScriptObjectAdapter {
public:
	static const VDXScriptObject sScriptObject;
};

template<class T>
const VDXScriptObject VDXVideoFilterScriptObjectAdapter<T>::sScriptObject = {
	NULL, (&T::sScriptMethods[0] == &VDXVideoFilter::sScriptMethods[0]) ? NULL : (VDXScriptFunctionDef*)static_cast<const VDXScriptFunctionDef*>(T::sScriptMethods), NULL
};

template<bool (*T_Routine)(VDXHWND)>
static bool VDXAPIENTRY VDXStaticAboutConfigureAdapter(VDXHWND parent) {
	return T_Routine(parent);
}

///////////////////////////////////////////////////////////////////////////
///	\class VDXVideoFilterDefinition
///
///	This template creates the FilterDefinition structure for you based on
///	your filter class.
///

struct VDXFilterDefinition2: public VDXFilterDefinition{
	FilterModDefinition filterMod;

	VDXFilterDefinition2() {
		fm = 0;
	}

	VDXFilterDefinition2(const VDXFilterDefinition2& a)
		:VDXFilterDefinition(a)
	{
		filterMod = a.filterMod;
		fm = &filterMod;
	}
};

template<class T>
class VDXVideoFilterDefinition : public VDXFilterDefinition2 {
public:
	VDXVideoFilterDefinition(const char *pszAuthor, const char *pszName, const char *pszDescription) {
		_next			= NULL;
		_prev			= NULL;
		_module			= NULL;

		name			= pszName;
		desc			= pszDescription;
		maker			= pszAuthor;
		private_data	= NULL;
		inst_data_size	= sizeof(T) + sizeof(VDXVideoFilter *);

		initProc		= FilterInit;
		deinitProc		= T::FilterDeinit;
		runProc			= T::FilterRun;
		paramProc		= T::FilterParam;
		configProc		= sizeof(VDXVideoFilterConfigureOverloadTest(&T::Configure)) > 1 ? T::FilterConfig : NULL;
		stringProc		= T::FilterString;
		startProc		= T::FilterStart;
		endProc			= T::FilterEnd;

		script_obj		= T::sScriptMethods ? const_cast<VDXScriptObject *>(&VDXVideoFilterScriptObjectAdapter<T>::sScriptObject) : 0;
		fssProc			= T::FilterScriptStr;

		stringProc2		= T::FilterString2;
		serializeProc	= T::FilterSerialize;
		deserializeProc	= T::FilterDeserialize;
		copyProc		= FilterCopy;
		copyProc2		= FilterCopy2;

		prefetchProc	= sizeof(VDXVideoFilterPrefetchOverloadTest(&T::Prefetch)) > 1 ? T::FilterPrefetch : NULL;
		prefetchProc2	= sizeof(VDXVideoFilterPrefetch2OverloadTest(&T::Prefetch2)) > 1 || sizeof(VDXVideoFilterPrefetchOverloadTest(&T::Prefetch)) > 1 ? T::FilterPrefetch2 : NULL;

		eventProc		= T::FilterEvent;

		accelRunProc	= sizeof(VDXVideoFilterAccelRunOverloadTest(&T::Prefetch)) > 1 ? T::FilterAccelRun : NULL;

		mSourceCountLowMinus1 = T::kMinInputCount - 1;
		mSourceCountHighMinus1 = T::kMaxInputCount - 1;

		mpStaticAboutProc = T::StaticAbout == VDXVideoFilter::StaticAbout ? NULL : VDXStaticAboutConfigureAdapter<T::StaticAbout>;
		mpStaticConfigureProc = T::StaticConfigure == VDXVideoFilter::StaticConfigure ? NULL :VDXStaticAboutConfigureAdapter<T::StaticConfigure>;

		filterMod.activateProc = T::FilterModActivate;
		filterMod.paramProc = T::FilterModParam;
	}

private:
	static int  __cdecl FilterInit     (VDXFilterActivation *fa, const VDXFilterFunctions *ff) {
		T *pThis = new((char *)fa->filter_data + sizeof(VDXVideoFilter *)) T;
		*(VDXVideoFilter **)fa->filter_data = static_cast<VDXVideoFilter *>(pThis);

		pThis->SetHooks(fa, ff);

		try {
			if (!pThis->Init()) {
				pThis->~T();
				return 1;
			}

			return 0;
		} catch(...) {
			pThis->~T();
			throw;
		}
	}

	static void __cdecl FilterCopy         (VDXFilterActivation *fa, const VDXFilterFunctions *ff, void *dst) {
		T *p = new((char *)dst + sizeof(VDXVideoFilter *)) T(*static_cast<T *>(*reinterpret_cast<VDXVideoFilter **>(fa->filter_data)));
		p->ff = ff;
		*(VDXVideoFilter **)dst = p;
	}

	static void __cdecl FilterCopy2        (VDXFilterActivation *fa, const VDXFilterFunctions *ff, void *dst, VDXFilterActivation *fanew, const VDXFilterFunctions *ffnew) {
		T *p = new((char *)dst + sizeof(VDXVideoFilter *)) T(*static_cast<T *>(*reinterpret_cast<VDXVideoFilter **>(fa->filter_data)));
		p->ff = ffnew;
		p->fa = fanew;
		*(VDXVideoFilter **)dst = p;
	}
};

#endif
