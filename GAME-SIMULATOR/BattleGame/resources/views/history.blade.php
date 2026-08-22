@extends('layout')

@section('title', 'Battle History')

@section('content')

    <div class="history-container">

        <h1>⚔ Battle History ⚔</h1>

        <table class="history-table">

            <thead>
            <tr>
                <th>ID</th>
                <th>Winner</th>
                <th>Date</th>
            </tr>
            </thead>

            <tbody>

            @forelse($battles as $battle)

                <tr>

                    <td>{{ $battle->id }}</td>

                    <td>{{ $battle->winner }}</td>

                    <td>{{ $battle->created_at->format('d.m.Y H:i') }}</td>

                </tr>

            @empty

                <tr>

                    <td colspan="3">
                        No battles yet.
                    </td>

                </tr>

            @endforelse

            </tbody>

        </table>

    </div>

@endsection
