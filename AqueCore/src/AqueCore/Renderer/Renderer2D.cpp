#include "AqueCore/Renderer/Renderer2D.h"

#include "AqueCore/Log.h"
#include "AqueCore/Renderer/Renderer.h"
#include "AqueCore/Renderer/Shader.h"
#include "AqueCore/Renderer/VertexArray.h"
#include "AqueCore/Utils/UTF8.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <memory>

#ifdef DrawText
#undef DrawText
#endif

namespace AQC
{
	struct Renderer2DData
	{
		Ref<Shader> QuadShader;
		Ref<VertexArray> QuadVertexArray;
		Ref<Texture2D> WhiteTexture;
		glm::mat4 ViewProjection{ 1.0f };
		Renderer2D::Statistics Stats;
	};

	static std::unique_ptr<Renderer2DData> s_Data;

	void Renderer2D::Init()
	{
		s_Data = std::make_unique<Renderer2DData>();

		const std::string vertexSrc = R"(
			#version 330 core

			layout(location = 0) in vec3 a_Position;
			layout(location = 1) in vec2 a_TexCoord;

			uniform mat4 u_ViewProjection;
			uniform mat4 u_Transform;

			out vec2 v_TexCoord;

			void main()
			{
				v_TexCoord = a_TexCoord;
				gl_Position = u_ViewProjection * u_Transform * vec4(a_Position, 1.0);
			}
		)";

		const std::string fragmentSrc = R"(
			#version 330 core

			in vec2 v_TexCoord;
			out vec4 color;

			uniform sampler2D u_Texture;
			uniform vec4 u_Tint;
			uniform float u_Tiling;
			uniform vec2 u_UVMin;
			uniform vec2 u_UVMax;

			void main()
			{
				vec2 uv = mix(u_UVMin, u_UVMax, v_TexCoord * u_Tiling);
				color = texture(u_Texture, uv) * u_Tint;
			}
		)";

		s_Data->QuadShader = Shader::Create(vertexSrc, fragmentSrc);

		// Unit quad centered on the origin.
		float vertices[] = {
			-0.5f, -0.5f, 0.0f,  0.0f, 0.0f,
			 0.5f, -0.5f, 0.0f,  1.0f, 0.0f,
			 0.5f,  0.5f, 0.0f,  1.0f, 1.0f,
			-0.5f,  0.5f, 0.0f,  0.0f, 1.0f
		};
		uint32_t indices[] = { 0, 1, 2, 2, 3, 0 };

		s_Data->QuadVertexArray = VertexArray::Create();

		Ref<VertexBuffer> vertexBuffer = VertexBuffer::Create(vertices, sizeof(vertices));
		vertexBuffer->SetLayout({
			{ ShaderDataType::Float3, "a_Position" },
			{ ShaderDataType::Float2, "a_TexCoord" }
		});
		s_Data->QuadVertexArray->AddVertexBuffer(vertexBuffer);

		Ref<IndexBuffer> indexBuffer = IndexBuffer::Create(indices, 6);
		s_Data->QuadVertexArray->SetIndexBuffer(indexBuffer);

		s_Data->WhiteTexture = Texture2D::Create(1, 1);
		const uint32_t whitePixel = 0xFFFFFFFF;
		s_Data->WhiteTexture->SetData(&whitePixel, sizeof(whitePixel));
	}

	void Renderer2D::Shutdown()
	{
		s_Data.reset();
	}

	void Renderer2D::BeginScene(const Camera& camera)
	{
		if (!s_Data)
			return;

		s_Data->ViewProjection = camera.GetViewProjectionMatrix();
		ResetStats();
	}

	void Renderer2D::EndScene()
	{
	}

	void Renderer2D::DrawQuad(const glm::vec2& position, const glm::vec2& size, const glm::vec4& color)
	{
		glm::mat4 transform = glm::translate(glm::mat4(1.0f), glm::vec3(position.x, position.y, 0.0f));
		transform = glm::scale(transform, glm::vec3(size.x, size.y, 1.0f));
		DrawQuad(transform, s_Data ? s_Data->WhiteTexture : nullptr, color, 1.0f);
	}

	void Renderer2D::DrawQuad(
		const glm::vec2& position,
		const glm::vec2& size,
		const Ref<Texture2D>& texture,
		const glm::vec4& tint,
		float tiling
	)
	{
		glm::mat4 transform = glm::translate(glm::mat4(1.0f), glm::vec3(position.x, position.y, 0.0f));
		transform = glm::scale(transform, glm::vec3(size.x, size.y, 1.0f));
		DrawQuad(transform, texture, tint, tiling);
	}

	void Renderer2D::DrawSprite(const Sprite& sprite)
	{
		glm::mat4 transform = glm::translate(glm::mat4(1.0f), glm::vec3(sprite.Position.x, sprite.Position.y, 0.0f));
		transform = glm::scale(transform, glm::vec3(sprite.Size.x, sprite.Size.y, 1.0f));
		DrawQuad(transform, sprite.Texture, sprite.Color, sprite.Tiling);
	}

	void Renderer2D::DrawText(
		const Ref<Font>& font,
		const std::string& text,
		const glm::vec2& position,
		const glm::vec4& color,
		float scale
	)
	{
		if (!s_Data || !font || text.empty())
			return;

		const Ref<Texture2D>& atlas = font->GetAtlas();
		if (!atlas)
			return;

		const float baseline = position.y - font->GetAscent() * scale;
		float penX = position.x;

		for (uint32_t codepoint : UTF8::Decode(text))
		{
			const Glyph glyph = font->GetGlyph(codepoint);
			if (!glyph.Valid)
				continue;

			if (glyph.Size.x > 0.0f && glyph.Size.y > 0.0f)
			{
				const float width = glyph.Size.x * scale;
				const float height = glyph.Size.y * scale;
				const float x = penX + glyph.Bearing.x * scale;
				const float top = baseline + glyph.Bearing.y * scale;
				const glm::vec2 center(x + width * 0.5f, top - height * 0.5f);

				glm::mat4 transform = glm::translate(glm::mat4(1.0f), glm::vec3(center.x, center.y, 0.0f));
				transform = glm::scale(transform, glm::vec3(width, height, 1.0f));

				DrawQuad(transform, atlas, color, 1.0f, glyph.UVMin, glyph.UVMax);
			}

			penX += glyph.Advance * scale;
		}
	}

	glm::vec2 Renderer2D::MeasureText(const Ref<Font>& font, const std::string& text, float scale)
	{
		if (!font)
			return glm::vec2(0.0f);

		return font->MeasureText(text, scale);
	}

	void Renderer2D::ResetStats()
	{
		if (!s_Data)
			return;

		s_Data->Stats = {};
	}

	const Renderer2D::Statistics& Renderer2D::GetStats()
	{
		static Statistics empty;
		return s_Data ? s_Data->Stats : empty;
	}

	void Renderer2D::DrawQuad(
		const glm::mat4& transform,
		const Ref<Texture2D>& texture,
		const glm::vec4& tint,
		float tiling,
		const glm::vec2& uvMin,
		const glm::vec2& uvMax
	)
	{
		if (!s_Data)
			return;

		const Ref<Texture2D>& textureToUse = texture ? texture : s_Data->WhiteTexture;

		s_Data->QuadShader->Bind();
		s_Data->QuadShader->SetMat4("u_ViewProjection", glm::value_ptr(s_Data->ViewProjection));
		s_Data->QuadShader->SetMat4("u_Transform", glm::value_ptr(transform));
		s_Data->QuadShader->SetFloat4("u_Tint", tint.x, tint.y, tint.z, tint.w);
		s_Data->QuadShader->SetFloat("u_Tiling", tiling);
		s_Data->QuadShader->SetFloat2("u_UVMin", uvMin.x, uvMin.y);
		s_Data->QuadShader->SetFloat2("u_UVMax", uvMax.x, uvMax.y);
		s_Data->QuadShader->SetInt("u_Texture", 0);

		textureToUse->Bind(0);
		Renderer::Submit(s_Data->QuadShader, s_Data->QuadVertexArray);

		s_Data->Stats.DrawCalls++;
		s_Data->Stats.QuadCount++;
	}
}
