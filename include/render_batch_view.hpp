#pragma once

#include <zerox_render_entity.h>

#include "spans.hpp"

namespace renderer
{
	struct BatchData;

	template<bool IsConst = false>
	struct RenderBatchView2D
	{
		DynamicSpan<RenderEntity2D, IsConst> entities;
		std::conditional_t<IsConst, const BatchData*, BatchData*> data{ nullptr };
	};

	using MutableBatchView2D	= RenderBatchView2D<>;
	using ConstBatchView2D		= RenderBatchView2D<true>;

	inline constexpr ConstBatchView2D toConst(const MutableBatchView2D& view)
	{
		return {
			.entities	= view.entities,
			.data		= view.data
		};
	}
}
