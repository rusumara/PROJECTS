@extends('layout')

@section('title', 'God of War')

@section('content')

    <div class="menu-page">

        <div class="menu-box">

            <h1 class="menu-title">
                ⚔ GOD OF WAR ⚔
            </h1>

            <h2 class="menu-subtitle">
                🛡 KRATOS VS THE WILD MONSTER 🐲
            </h2>

            <div class="menu-buttons">

                <form action="/battle">

                    <button class="start-btn">

                        ⚔ START BATTLE ⚔

                    </button>

                </form>

                <form action="{{ route('battle.history') }}">

                    <button class="history-btn">

                        📜 HISTORY

                    </button>

                </form>

            </div>

        </div>

    </div>

@endsection
